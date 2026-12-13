// decl
#include "D3D12RenderDevice.h"

// std
#include <algorithm>
#include <cstdint>
#include <memory>
#include <vector>
#include <string>
#include <cstddef>
#include <cstring>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
// nvrhi
#include <nvrhi/nvrhi.h>
#include <nvrhi/d3d12.h>
#include <nvrhi/validation.h>
// windows / com
#include <windows.h>
#include <wrl/client.h>
// directx 12
#include <directx/d3d12.h>
#include <directx/d3dx12.h>
#include <dxgi1_6.h>
#include <dxcapi.h>

// target
#include "suffer/rhi/d3d12/D3D12.h"
#include "Constants.h"

namespace {

std::string getAdapterName(const DXGI_ADAPTER_DESC& aDesc)
{
    const size_t length = wcsnlen(static_cast<LPCWCH>(aDesc.Description), _countof(aDesc.Description));

    std::string name;
    name.resize(length);
    WideCharToMultiByte(CP_UTF8, 0, static_cast<LPCWCH>(aDesc.Description), static_cast<int>(length), name.data(), static_cast<int>(name.size()), nullptr, nullptr);

    return name;
}

}

namespace suffer::rhi::d3d12 {

core::Scope<RenderDevice> createRenderDevice(const RenderDeviceDesc& desc, suffer::platform::IWindow& window)
{
    return D3D12RenderDevice::create(desc, window);
}

D3D12RenderDevice::~D3D12RenderDevice()
{
    releaseRenderTargets();

    m_nvrhiDevice = nullptr;
    m_swapChain = nullptr;

    for (HANDLE event : m_frameFenceEvents)
    {
        if (event != nullptr)
        {
            CloseHandle(event);
        }
    }
    m_frameFenceEvents.clear();

    m_frameFence = nullptr;
    m_copyQueue = nullptr;
    m_computeQueue = nullptr;
    m_graphicsQueue = nullptr;
    m_device = nullptr;
    m_dxgiAdapter = nullptr;
    m_dxgiFactory = nullptr;
}

core::Scope<D3D12RenderDevice> D3D12RenderDevice::create(const RenderDeviceDesc& desc, suffer::platform::IWindow& window)
{
    auto device = core::Scope<D3D12RenderDevice>{ new D3D12RenderDevice{} };
    if (!device->init(desc, window))
    {
        return nullptr;
    }
    return device;
}

bool D3D12RenderDevice::init(const RenderDeviceDesc& desc, suffer::platform::IWindow& window)
{
    m_vsyncEnabled = desc.vsyncEnabled;

    HRESULT hr = E_FAIL;
    UINT factoryFlags = 0;

    if (desc.enableDebugRuntime)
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

    if (desc.enableGPUValidation)
    {
        nvrhi::RefCountPtr<ID3D12Debug3> debugController3;
        hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debugController3));

        if (SUCCEEDED(hr))
        {
            debugController3->SetEnableGPUBasedValidation(true);
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "Cannot enable GPU-based validation, ID3D12Debug3 is not available. Error code: {:#010x}",
                static_cast<std::uint32_t>(hr));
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

    if (!createAdapter(desc))
    {
        return false;
    }

    if (!createDevice(desc))
    {
        return false;
    }

    if (!createSwapChain(desc, window))
    {
        return false;
    }

    if (!createFence(desc))
    {
        return false;
    }

    return true;
}

bool D3D12RenderDevice::createAdapter(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;
    const int adapterIndex = std::max(desc.adapterIndex, 0);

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
        m_rendererName = getAdapterName(aDesc);
    }
    else
    {
        SUFFER_LOG_WARN(D3D12LogCategory, "GetDesc failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        m_rendererName = "???";
    }

    return true;
}

bool D3D12RenderDevice::createDevice(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    hr = D3D12CreateDevice(m_dxgiAdapter, D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&m_device));

    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "D3D12CreateDevice failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    if (desc.enableDebugRuntime)
    {
        nvrhi::RefCountPtr<ID3D12InfoQueue> infoQueue;
        m_device->QueryInterface(&infoQueue);

        if (infoQueue)
        {
#ifdef _DEBUG
            if (desc.treatWarningsAsErrors)
            {
                infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
            }

            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
#endif
        }
    }

    if (!createCommandQueues(desc))
    {
        return false;
    }

    if (!createNvrhiDevice(desc))
    {
        return false;
    }

    return true;
}

bool D3D12RenderDevice::createCommandQueues(const RenderDeviceDesc& desc)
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

    if (desc.enableComputeQueue)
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

    if (desc.enableCopyQueue)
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

bool D3D12RenderDevice::createNvrhiDevice(const RenderDeviceDesc& desc)
{
    nvrhi::d3d12::DeviceDesc deviceDesc{};
    deviceDesc.errorCB = desc.messageCallback ? desc.messageCallback : &DefaultMessageCallback::getInstance();
    deviceDesc.pDevice = m_device;
    deviceDesc.pGraphicsCommandQueue = m_graphicsQueue;
    deviceDesc.pComputeCommandQueue = m_computeQueue;
    deviceDesc.pCopyCommandQueue = m_copyQueue;
    deviceDesc.enableHeapDirectlyIndexed = desc.enableHeapDirectlyIndexed;
    deviceDesc.logBufferLifetime = desc.logBufferLifetime;

    m_nvrhiDevice = nvrhi::d3d12::createDevice(deviceDesc);
    if (!m_nvrhiDevice)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "nvrhi::d3d12::createDevice failed.");
        return false;
    }

    if (desc.enableNvrhiValidationLayer)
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

bool D3D12RenderDevice::createSwapChain(const RenderDeviceDesc& desc, suffer::platform::IWindow& window)
{
    HRESULT hr = E_FAIL;

    m_hwnd = static_cast<HWND>(window.getNativeWindowHandle());

    ZeroMemory(&m_swapChainDesc, sizeof(m_swapChainDesc));
    m_swapChainDesc.Width = static_cast<UINT>(desc.backBufferWidth);
    m_swapChainDesc.Height = static_cast<UINT>(desc.backBufferHeight);
    // Special processing for sRGB swap chain formats.
    // DXGI will not create a swap chain with an sRGB format, but its contents will be interpreted as sRGB.
    // So we need to use a non-sRGB format here, but store the true sRGB format for later framebuffer creation.
    switch (desc.swapChainFormat)
    {
    case nvrhi::Format::SRGBA8_UNORM:
        m_swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        break;
    case nvrhi::Format::SBGRA8_UNORM:
        m_swapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        break;
    default:
        m_swapChainDesc.Format = nvrhi::d3d12::convertFormat(desc.swapChainFormat);
    }
    m_swapChainDesc.Stereo = FALSE;
    m_swapChainDesc.SampleDesc.Count = static_cast<UINT>(desc.swapChainSampleCount);
    m_swapChainDesc.SampleDesc.Quality = static_cast<UINT>(desc.swapChainSampleQuality);
    m_swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    m_swapChainDesc.BufferCount = static_cast<UINT>(desc.swapChainBufferCount);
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
    m_fullScreenDesc.RefreshRate.Numerator = static_cast<UINT>(desc.refreshRate);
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

    return createRenderTargets(desc);
}

bool D3D12RenderDevice::createRenderTargets(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    m_swapChainBuffers.resize(m_swapChainDesc.BufferCount);
    m_rhiSwapChainBuffers.resize(m_swapChainDesc.BufferCount);

    for (UINT i = 0; i < m_swapChainDesc.BufferCount; ++i)
    {
        hr = m_swapChain->GetBuffer(i, IID_PPV_ARGS(&m_swapChainBuffers[i]));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "GetBuffer failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }

        nvrhi::TextureDesc textureDesc{};
        textureDesc.width = static_cast<uint32_t>(m_swapChainDesc.Width);
        textureDesc.height = static_cast<uint32_t>(m_swapChainDesc.Height);
        textureDesc.sampleCount = m_swapChainDesc.SampleDesc.Count;
        textureDesc.sampleQuality = m_swapChainDesc.SampleDesc.Quality;
        textureDesc.format = desc.swapChainFormat;
        textureDesc.debugName = "SwapChainBuffer";
        textureDesc.isRenderTarget = true;
        textureDesc.isUAV = false;
        textureDesc.initialState = nvrhi::ResourceStates::Present;
        textureDesc.keepInitialState = true;

        m_rhiSwapChainBuffers[i] = m_nvrhiDevice->createHandleForNativeTexture(
            nvrhi::ObjectTypes::D3D12_Resource,
            nvrhi::Object(m_swapChainBuffers[i]),
            textureDesc);
    }

    return true;
}

bool D3D12RenderDevice::createFence(const RenderDeviceDesc& desc)
{
    const HRESULT hr = m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_frameFence));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateFence failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    for (UINT bufferIndex = 0; bufferIndex < desc.swapChainBufferCount; bufferIndex++)
    {
        m_frameFenceEvents.push_back(CreateEvent(nullptr, false, true, nullptr));
    }

    return true;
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

    // Set the events so that WaitForSingleObject in OneFrame will not hang later
    for (HANDLE e : m_frameFenceEvents)
    {
        SetEvent(e);
    }

    // Release the old buffers because ResizeBuffers requires that
    m_rhiSwapChainBuffers.clear();
    m_swapChainBuffers.clear();
}

bool D3D12RenderDevice::beginFrame()
{
    auto bufferIndex = m_swapChain->GetCurrentBackBufferIndex();

    WaitForSingleObject(m_frameFenceEvents[bufferIndex], INFINITE);

    return true;
}

bool D3D12RenderDevice::endFrame()
{
    auto bufferIndex = m_swapChain->GetCurrentBackBufferIndex();

    UINT presentFlags = 0;
    if (!m_vsyncEnabled && m_fullScreenDesc.Windowed && m_tearingSupported)
    {
        presentFlags |= DXGI_PRESENT_ALLOW_TEARING;
    }

    const HRESULT hr = m_swapChain->Present(m_vsyncEnabled ? 1 : 0, presentFlags);

    m_frameFence->SetEventOnCompletion(m_frameCount, m_frameFenceEvents[bufferIndex]);
    m_graphicsQueue->Signal(m_frameFence, m_frameCount);
    m_nvrhiDevice->runGarbageCollection();
    m_frameCount++;
    return SUCCEEDED(hr);
}

}
