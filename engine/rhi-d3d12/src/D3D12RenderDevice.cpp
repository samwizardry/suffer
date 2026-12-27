// decl
#include "D3D12RenderDevice.h"

// std
#include <array>
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// deps
#include <nvrhi/nvrhi.h>
#include <nvrhi/d3d12.h>
#include <nvrhi/validation.h>
#include <windows.h>
#include <directx/d3d12.h>
#include <directx/d3dx12.h>
#include <dxgi1_6.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/Events.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/rhi/d3d12/D3D12.h>

// target
#include "Constants.h"
#include "Utils.h"

namespace {

[[nodiscard]] const char* featureLevelToString(D3D_FEATURE_LEVEL level) noexcept
{
    switch (level)
    {
    case D3D_FEATURE_LEVEL_12_2: return "12_2";
    case D3D_FEATURE_LEVEL_12_1: return "12_1";
    case D3D_FEATURE_LEVEL_12_0: return "12_0";
    default:                     return "unknown";
    }
}

void __stdcall d3d12MessageCallback(
    D3D12_MESSAGE_CATEGORY /*category*/,
    D3D12_MESSAGE_SEVERITY severity,
    D3D12_MESSAGE_ID id,
    LPCSTR description,
    void* /*context*/)
{
    const char* text = (description != nullptr) ? description : "<no description>";
    const auto idValue = static_cast<std::uint32_t>(id);

    switch (severity)
    {
    case D3D12_MESSAGE_SEVERITY_CORRUPTION:
        SUFFER_LOG_FATAL(suffer::rhi::d3d12::D3D12LogCategory, "[D3D12 #{}] {}", idValue, text);
        break;
    case D3D12_MESSAGE_SEVERITY_ERROR:
        SUFFER_LOG_ERROR(suffer::rhi::d3d12::D3D12LogCategory, "[D3D12 #{}] {}", idValue, text);
        break;
    case D3D12_MESSAGE_SEVERITY_WARNING:
        SUFFER_LOG_WARN(suffer::rhi::d3d12::D3D12LogCategory, "[D3D12 #{}] {}", idValue, text);
        break;
    case D3D12_MESSAGE_SEVERITY_INFO:
        SUFFER_LOG_INFO(suffer::rhi::d3d12::D3D12LogCategory, "[D3D12 #{}] {}", idValue, text);
        break;
    case D3D12_MESSAGE_SEVERITY_MESSAGE:
    default:
        SUFFER_LOG_DEBUG(suffer::rhi::d3d12::D3D12LogCategory, "[D3D12 #{}] {}", idValue, text);
        break;
    }
}

}

namespace suffer::rhi::d3d12 {

core::Scope<IRenderDevice> createRenderDevice(const RenderDeviceDesc& desc, platform::IWindow& window, core::EventBus& eventBus)
{
    return D3D12RenderDevice::create(desc, window, eventBus);
}

D3D12RenderDevice::D3D12RenderDevice(const RenderDeviceDesc& desc, core::EventBus& bus)
    : m_desc{ desc }
    , m_events{ bus }
    , m_pendingWidth{ m_desc.backBufferWidth }
    , m_pendingHeight{ m_desc.backBufferHeight }
    , m_windowVisible{ m_desc.backBufferWidth > 0 && m_desc.backBufferHeight > 0 }
{
}

D3D12RenderDevice::~D3D12RenderDevice()
{
    m_events.reset();

    releaseRenderTargets();

    m_nvrhiDevice = nullptr;
    m_swapChain = nullptr;

    if (m_fenceEvent != nullptr)
    {
        CloseHandle(m_fenceEvent);
        m_fenceEvent = nullptr;
    }

    m_frameFenceValues.clear();
    m_frameFence = nullptr;

    m_copyQueue = nullptr;
    m_computeQueue = nullptr;
    m_graphicsQueue = nullptr;

    if (m_infoQueue && m_infoQueueCallbackCookie != 0)
    {
        m_infoQueue->UnregisterMessageCallback(m_infoQueueCallbackCookie);
        m_infoQueueCallbackCookie = 0;
    }
    m_infoQueue = nullptr;

    m_device = nullptr;
    m_dxgiAdapter = nullptr;
    m_dxgiFactory = nullptr;
}

//------------------------------------------------------------------------------
// Static
//------------------------------------------------------------------------------

core::Scope<D3D12RenderDevice> D3D12RenderDevice::create(const RenderDeviceDesc& desc, platform::IWindow& window, core::EventBus& eventBus)
{
    core::Scope<D3D12RenderDevice> device{ new D3D12RenderDevice{ desc, eventBus } };
    if (!device->init(window))
    {
        return nullptr;
    }
    return device;
}

//------------------------------------------------------------------------------
// Public
//------------------------------------------------------------------------------

bool D3D12RenderDevice::beginFrame()
{
    if (m_minimized || !m_windowVisible)
    {
        return false;
    }

    if (m_resizePending)
    {
        if (!resizeSwapChain())
        {
            return false;
        }
        m_resizePending = false;
    }

    const UINT bufferIndex = m_swapChain->GetCurrentBackBufferIndex();
    const UINT64 targetFenceValue = m_frameFenceValues[bufferIndex];

    if (targetFenceValue != 0 && m_frameFence->GetCompletedValue() < targetFenceValue)
    {
        const HRESULT hr = m_frameFence->SetEventOnCompletion(targetFenceValue, m_fenceEvent);
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "SetEventOnCompletion failed: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }

        constexpr DWORD FenceTimeoutMs = 5000;
        const DWORD waitResult = WaitForSingleObjectEx(m_fenceEvent, FenceTimeoutMs, FALSE);
        if (waitResult != WAIT_OBJECT_0)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "GPU fence wait timed out or failed with error code: {:#010x}",
                static_cast<std::uint32_t>(waitResult));

            logDeviceRemoved(m_device->GetDeviceRemovedReason());
            return false;
        }
    }

    return true;
}

bool D3D12RenderDevice::endFrame()
{
    const UINT bufferIndex = m_swapChain->GetCurrentBackBufferIndex();

    UINT presentFlags = 0;
    if (!m_desc.vsyncEnabled && m_fullScreenDesc.Windowed && m_tearingSupported)
    {
        presentFlags |= DXGI_PRESENT_ALLOW_TEARING;
    }

    HRESULT hr = m_swapChain->Present(m_desc.vsyncEnabled ? 1 : 0, presentFlags);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "IDXGISwapChain::Present failed: {:#010x}",
            static_cast<std::uint32_t>(hr));
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET || hr == DXGI_ERROR_DEVICE_HUNG)
        {
            logDeviceRemoved(hr);
        }
        return false;
    }

    const UINT64 fenceValue = ++m_nextFenceValue;
    hr = m_graphicsQueue->Signal(m_frameFence, fenceValue);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "ID3D12CommandQueue::Signal failed: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    m_frameFenceValues[bufferIndex] = fenceValue;
    m_nvrhiDevice->runGarbageCollection();
    return true;
}

//------------------------------------------------------------------------------
// Private
//------------------------------------------------------------------------------

bool D3D12RenderDevice::init(platform::IWindow& window)
{
    HRESULT hr = E_FAIL;
    UINT factoryFlags = 0;

    if (m_desc.enableDebugRuntime || m_desc.enableGPUValidation)
    {
        factoryFlags = DXGI_CREATE_FACTORY_DEBUG;

        // Enable the D3D12 debug layer.
        nvrhi::RefCountPtr<ID3D12Debug> debugController;
        hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debugController));
        if (SUCCEEDED(hr))
        {
            debugController->EnableDebugLayer();
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "Cannot enable DX12 debug runtime, ID3D12Debug is not available. Error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
        }
    }

    if (m_desc.enableGPUValidation)
    {
        nvrhi::RefCountPtr<ID3D12Debug3> debugController3;
        hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debugController3));
        if (SUCCEEDED(hr))
        {
            debugController3->SetEnableGPUBasedValidation(TRUE);
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "Cannot enable GPU-based validation, ID3D12Debug3 is not available. Error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
        }
    }

    if (m_desc.enableDred)
    {
        nvrhi::RefCountPtr<ID3D12DeviceRemovedExtendedDataSettings1> dredSettings;
        if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&dredSettings))))
        {
            dredSettings->SetAutoBreadcrumbsEnablement(D3D12_DRED_ENABLEMENT_FORCED_ON);
            dredSettings->SetPageFaultEnablement(D3D12_DRED_ENABLEMENT_FORCED_ON);
        }
    }

    hr = CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(&m_dxgiFactory));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory,
            "CreateDXGIFactory2 failed with error code: {:#010x}\n"
            "For more info, get log from debug D3D runtime:\n"
            "\t(1) Install DX SDK, and enable Debug D3D from DX Control Panel Utility.\n"
            "\t(2) Install and start DbgView.\n"
            "\t(3) Try running the program again.",
            static_cast<std::uint32_t>(hr));

        return false;
    }

    if (!createAdapter())
    {
        return false;
    }

    if (!createDevice())
    {
        return false;
    }

    if (!createFence())
    {
        return false;
    }

    if (!createSwapChain(window))
    {
        return false;
    }

    m_events.subscribe(this, &D3D12RenderDevice::onResize);
    m_events.subscribe(this, &D3D12RenderDevice::onMinimized);

    return true;
}

bool D3D12RenderDevice::createAdapter()
{
    HRESULT hr = E_FAIL;
    const int adapterIndex = std::max(m_desc.adapterIndex, 0);

    hr = m_dxgiFactory->EnumAdapterByGpuPreference(
        static_cast<UINT>(adapterIndex),
        DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
        IID_PPV_ARGS(&m_dxgiAdapter));

    if (FAILED(hr))
    {
        if (adapterIndex == 0)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot find any DXGI adapters in the system. Error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
        }
        else
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "The specified DXGI adapter {} does not exist. Error code: {:#010x}",
                adapterIndex, static_cast<std::uint32_t>(hr));
        }
        return false;
    }

    DXGI_ADAPTER_DESC aDesc;
    hr = m_dxgiAdapter->GetDesc(&aDesc);
    if (SUCCEEDED(hr))
    {
        if (!suffer::rhi::d3d12::wstringToUtf8(aDesc.Description, m_rendererName))
        {
            SUFFER_LOG_ERROR(suffer::rhi::d3d12::D3D12LogCategory, "Failed to retrieve the adapter name in UTF8 format.");
            m_rendererName = "???";
        }
    }
    else
    {
        SUFFER_LOG_WARN(D3D12LogCategory, "GetDesc failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        m_rendererName = "???";
    }

    return true;
}

bool D3D12RenderDevice::createDevice()
{
    constexpr std::array<D3D_FEATURE_LEVEL, 3> featureLevels{
        D3D_FEATURE_LEVEL_12_2,
        D3D_FEATURE_LEVEL_12_1,
        D3D_FEATURE_LEVEL_12_0
    };

    HRESULT hr = E_FAIL;
    D3D_FEATURE_LEVEL selectedLevel = D3D_FEATURE_LEVEL_12_0;

    for (const D3D_FEATURE_LEVEL level : featureLevels)
    {
        hr = D3D12CreateDevice(m_dxgiAdapter, level, IID_PPV_ARGS(&m_device));
        if (SUCCEEDED(hr))
        {
            selectedLevel = level;
            break;
        }
    }

    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "D3D12CreateDevice failed for all feature levels (12_2..12_0). Error code: {:#010x}",
            static_cast<std::uint32_t>(hr));
        return false;
    }

    SUFFER_LOG_INFO(D3D12LogCategory, "Created D3D12 device with Feature Level {}.",
        featureLevelToString(selectedLevel));

    if (m_desc.enableDebugRuntime || m_desc.enableGPUValidation)
    {
        if (SUCCEEDED(m_device->QueryInterface(IID_PPV_ARGS(&m_infoQueue))))
        {
            if (m_desc.treatWarningsAsErrors)
            {
                m_infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, TRUE);
            }
            m_infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, TRUE);
            m_infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);

            if (FAILED(m_infoQueue->RegisterMessageCallback(
                &d3d12MessageCallback,
                D3D12_MESSAGE_CALLBACK_FLAG_NONE,
                nullptr,
                &m_infoQueueCallbackCookie)))
            {
                SUFFER_LOG_WARN(D3D12LogCategory, "Failed to RegisterMessageCallback.");
                m_infoQueueCallbackCookie = 0;
            }
        }
        else
        {
            nvrhi::RefCountPtr<ID3D12InfoQueue> fallbackQueue;
            if (SUCCEEDED(m_device->QueryInterface(IID_PPV_ARGS(&fallbackQueue))))
            {
                if (m_desc.treatWarningsAsErrors)
                {
                    fallbackQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, TRUE);
                }
                fallbackQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, TRUE);
                fallbackQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);
            }
        }
    }

    if (!createCommandQueues())
    {
        return false;
    }

    if (!createNvrhiDevice())
    {
        return false;
    }

    return true;
}

bool D3D12RenderDevice::createCommandQueues()
{
    HRESULT hr = E_FAIL;

    D3D12_COMMAND_QUEUE_DESC queueDesc;
    ZeroMemory(&queueDesc, sizeof(queueDesc));
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Priority = 0;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queueDesc.NodeMask = 1;

    hr = m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_graphicsQueue));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }
    m_graphicsQueue->SetName(L"Graphics Queue");

    if (m_desc.enableComputeQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
        hr = m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_computeQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_computeQueue->SetName(L"Compute Queue");
    }

    if (m_desc.enableCopyQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COPY;
        hr = m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_copyQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_copyQueue->SetName(L"Copy Queue");
    }

    return true;
}

bool D3D12RenderDevice::createNvrhiDevice()
{
    nvrhi::d3d12::DeviceDesc deviceDesc{};
    deviceDesc.errorCB = m_desc.messageCallback ? m_desc.messageCallback : &DefaultMessageCallback::getInstance();
    deviceDesc.pDevice = m_device;
    deviceDesc.pGraphicsCommandQueue = m_graphicsQueue;
    deviceDesc.pComputeCommandQueue = m_computeQueue;
    deviceDesc.pCopyCommandQueue = m_copyQueue;
    deviceDesc.enableHeapDirectlyIndexed = m_desc.enableHeapDirectlyIndexed;
    deviceDesc.logBufferLifetime = m_desc.logBufferLifetime;

    m_nvrhiDevice = nvrhi::d3d12::createDevice(deviceDesc);
    if (!m_nvrhiDevice)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "nvrhi::d3d12::createDevice failed.");
        return false;
    }

    if (m_desc.enableNvrhiValidationLayer)
    {
        m_nvrhiDevice = nvrhi::validation::createValidationLayer(m_nvrhiDevice);
    }

    if (!m_nvrhiDevice)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "nvrhi::validation::createValidationLayer failed.");
        return false;
    }

    return true;
}

bool D3D12RenderDevice::createFence()
{
    const HRESULT hr = m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_frameFence));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateFence failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (m_fenceEvent == nullptr)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateEventW failed for frame fence.");
        return false;
    }

    m_frameFenceValues.assign(m_desc.swapChainBufferCount, 0);
    m_nextFenceValue = 0;

    return true;
}

bool D3D12RenderDevice::createSwapChain(platform::IWindow& window)
{
    HRESULT hr = E_FAIL;

    m_windowId = window.getWindowId();
    m_hwnd = static_cast<HWND>(window.getNativeWindowHandle());

    ZeroMemory(&m_swapChainDesc, sizeof(m_swapChainDesc));
    m_swapChainDesc.Width = static_cast<UINT>(m_desc.backBufferWidth);
    m_swapChainDesc.Height = static_cast<UINT>(m_desc.backBufferHeight);
    // Special processing for sRGB swap chain formats.
    // DXGI will not create a swap chain with an sRGB format, but its contents will be interpreted as sRGB.
    // So we need to use a non-sRGB format here, but store the true sRGB format for later framebuffer creation.
    switch (m_desc.swapChainFormat)
    {
    case nvrhi::Format::SRGBA8_UNORM:
        m_swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        break;
    case nvrhi::Format::SBGRA8_UNORM:
        m_swapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        break;
    default:
        m_swapChainDesc.Format = nvrhi::d3d12::convertFormat(m_desc.swapChainFormat);
    }
    m_swapChainDesc.Stereo = FALSE;
    m_swapChainDesc.SampleDesc.Count = static_cast<UINT>(m_desc.swapChainSampleCount);
    m_swapChainDesc.SampleDesc.Quality = static_cast<UINT>(m_desc.swapChainSampleQuality);
    m_swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    m_swapChainDesc.BufferCount = static_cast<UINT>(m_desc.swapChainBufferCount);
    m_swapChainDesc.Scaling = DXGI_SCALING_STRETCH;
    m_swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    m_swapChainDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    m_swapChainDesc.Flags = 0;

    BOOL supported = FALSE;
    if (SUCCEEDED(m_dxgiFactory->CheckFeatureSupport(
        DXGI_FEATURE_PRESENT_ALLOW_TEARING,
        &supported,
        sizeof(supported))))
    {
        m_tearingSupported = (supported != FALSE);
    }

    if (m_tearingSupported)
    {
        m_swapChainDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
    }

    ZeroMemory(&m_fullScreenDesc, sizeof(m_fullScreenDesc));
    m_fullScreenDesc.RefreshRate.Numerator = static_cast<UINT>(m_desc.refreshRate);
    m_fullScreenDesc.RefreshRate.Denominator = 1;
    m_fullScreenDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE;
    m_fullScreenDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    m_fullScreenDesc.Windowed = TRUE; // DXGI always windowed; fullscreen handled by SDL

    nvrhi::RefCountPtr<IDXGISwapChain1> swapChain1;
    hr = m_dxgiFactory->CreateSwapChainForHwnd(m_graphicsQueue, m_hwnd, &m_swapChainDesc, &m_fullScreenDesc, nullptr, &swapChain1);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateSwapChainForHwnd failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    hr = swapChain1->QueryInterface(IID_PPV_ARGS(&m_swapChain));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "QueryInterface(IDXGISwapChain3) failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    m_dxgiFactory->MakeWindowAssociation(m_hwnd, DXGI_MWA_NO_ALT_ENTER);

    return createRenderTargets();
}

bool D3D12RenderDevice::createRenderTargets()
{
    bool result = true;

    m_swapChainBuffers.resize(m_swapChainDesc.BufferCount);
    m_rhiSwapChainBuffers.resize(m_swapChainDesc.BufferCount);
    m_swapChainFramebuffers.resize(m_swapChainDesc.BufferCount);

    for (UINT i = 0; i < m_swapChainDesc.BufferCount; ++i)
    {
        const HRESULT hr = m_swapChain->GetBuffer(i, IID_PPV_ARGS(&m_swapChainBuffers[i]));
        result = SUCCEEDED(hr);
        if (!result)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "GetBuffer failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            break;
        }

        nvrhi::TextureDesc textureDesc{};
        textureDesc.width = static_cast<std::uint32_t>(m_swapChainDesc.Width);
        textureDesc.height = static_cast<std::uint32_t>(m_swapChainDesc.Height);
        textureDesc.sampleCount = m_swapChainDesc.SampleDesc.Count;
        textureDesc.sampleQuality = m_swapChainDesc.SampleDesc.Quality;
        textureDesc.format = m_desc.swapChainFormat;
        textureDesc.debugName = "SwapChainBuffer";
        textureDesc.isRenderTarget = true;
        textureDesc.isUAV = false;
        textureDesc.initialState = nvrhi::ResourceStates::Present;
        textureDesc.keepInitialState = true;

        m_rhiSwapChainBuffers[i] = m_nvrhiDevice->createHandleForNativeTexture(
            nvrhi::ObjectTypes::D3D12_Resource,
            nvrhi::Object(m_swapChainBuffers[i]),
            textureDesc);

        result = m_rhiSwapChainBuffers[i].Get() != nullptr;
        if (!result)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "createHandleForNativeTexture failed.");
            break;
        }

        const nvrhi::FramebufferDesc fbDesc = nvrhi::FramebufferDesc{}
        .addColorAttachment(m_rhiSwapChainBuffers[i].Get());

        m_swapChainFramebuffers[i] = m_nvrhiDevice->createFramebuffer(fbDesc);

        result = m_swapChainFramebuffers[i].Get() != nullptr;
        if (!result)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "createFramebuffer failed.");
            break;
        }
    }

    if (!result)
    {
        m_swapChainFramebuffers.clear();
        m_rhiSwapChainBuffers.clear();
        m_swapChainBuffers.clear();
    }

    return result;
}

void D3D12RenderDevice::releaseRenderTargets()
{
    if (m_nvrhiDevice)
    {
        // Make sure that all frames have finished rendering
        m_nvrhiDevice->waitForIdle();

        // Release all in-flight references to the render targets
        m_nvrhiDevice->runGarbageCollection();
    }

    std::fill(m_frameFenceValues.begin(), m_frameFenceValues.end(), 0);
    // Reset fence values to 0 so the initial frame synchronization check passes immediately
    std::fill(m_frameFenceValues.begin(), m_frameFenceValues.end(), 0);

    // Release the old buffers because ResizeBuffers requires that
    m_swapChainFramebuffers.clear();
    m_rhiSwapChainBuffers.clear();
    m_swapChainBuffers.clear();
}

bool D3D12RenderDevice::resizeSwapChain()
{
    releaseRenderTargets();

    SUFFER_LOG_DEBUG(D3D12LogCategory, "resizeSwapChain ({}, {}) -> ({}, {})",
        m_swapChainDesc.Width,
        m_swapChainDesc.Height,
        m_pendingWidth,
        m_pendingHeight);

    const HRESULT hr = m_swapChain->ResizeBuffers(m_swapChainDesc.BufferCount,
        m_pendingWidth,
        m_pendingHeight,
        m_swapChainDesc.Format,
        m_swapChainDesc.Flags);

    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "ResizeBuffers failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    m_swapChainDesc.Width = m_pendingWidth;
    m_swapChainDesc.Height = m_pendingHeight;
    m_desc.backBufferWidth = m_swapChainDesc.Width;
    m_desc.backBufferHeight = m_swapChainDesc.Height;

    if (!createRenderTargets())
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "createRenderTargets failed.");
        return false;
    }

    m_events.trigger(core::SwapChainResizeEvent{
        .width = m_swapChainDesc.Width,
        .height = m_swapChainDesc.Height });

    return true;
}

void D3D12RenderDevice::logDeviceRemoved(HRESULT hr) const
{
    const HRESULT reason = m_device ? m_device->GetDeviceRemovedReason() : hr;
    SUFFER_LOG_FATAL(D3D12LogCategory, "D3D12 Device Removed! Present/Wait HR={:#010x}, Reason={:#010x}",
        static_cast<std::uint32_t>(hr),
        static_cast<std::uint32_t>(reason));

    if (!m_device)
    {
        return;
    }

    nvrhi::RefCountPtr<ID3D12DeviceRemovedExtendedData1> dred;
    if (FAILED(m_device->QueryInterface(IID_PPV_ARGS(&dred))))
    {
        return;
    }

    D3D12_DRED_AUTO_BREADCRUMBS_OUTPUT1 breadcrumbs{};
    if (SUCCEEDED(dred->GetAutoBreadcrumbsOutput1(&breadcrumbs)))
    {
        for (const D3D12_AUTO_BREADCRUMB_NODE1* node = breadcrumbs.pHeadAutoBreadcrumbNode;
            node != nullptr;
            node = node->pNext)
        {
            const UINT32 completed = (node->pLastBreadcrumbValue != nullptr) ? *node->pLastBreadcrumbValue : 0u;
            if (completed == node->BreadcrumbCount)
            {
                continue; // этот command list полностью завершился
            }

            const char* listName = (node->pCommandListDebugNameA != nullptr) ? node->pCommandListDebugNameA : "<unnamed>";
            SUFFER_LOG_ERROR(D3D12LogCategory, "DRED Breadcrumb [{}]: completed {}/{} ops",
                listName, completed, node->BreadcrumbCount);

            if (node->pCommandHistory != nullptr && completed < node->BreadcrumbCount)
            {
                SUFFER_LOG_ERROR(D3D12LogCategory, "  Next incomplete op enum value: {}",
                    static_cast<std::uint32_t>(node->pCommandHistory[completed]));
            }
        }
    }

    D3D12_DRED_PAGE_FAULT_OUTPUT1 pageFault{};
    if (SUCCEEDED(dred->GetPageFaultAllocationOutput1(&pageFault)) && pageFault.PageFaultVA != 0)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "DRED Page Fault at GPU VA: {:#018x}", pageFault.PageFaultVA);
    }
}

//------------------------------------------------------------------------------
// Events
//------------------------------------------------------------------------------

void D3D12RenderDevice::onResize(const core::WindowResizeEvent& event)
{
    if ((event.windowId != m_windowId) ||
        (m_pendingWidth == event.width && m_pendingHeight == event.height))
    {
        return;
    }

    SUFFER_LOG_DEBUG(D3D12LogCategory, "onResize ({}, {})", event.width, event.height);

    m_pendingWidth = event.width;
    m_pendingHeight = event.height;
    m_windowVisible = event.width > 0 && event.height > 0;
    m_resizePending = m_windowVisible && (m_pendingWidth != m_swapChainDesc.Width || m_pendingHeight != m_swapChainDesc.Height);
}

void D3D12RenderDevice::onMinimized(const core::WindowMinimizedEvent& event)
{
    if (event.windowId != m_windowId)
    {
        return;
    }

    SUFFER_LOG_DEBUG(D3D12LogCategory, "onMinimized ({})", event.minimized);

    m_minimized = event.minimized;
}

}
