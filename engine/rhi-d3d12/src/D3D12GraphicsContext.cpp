// decl
#include "D3D12GraphicsContext.h"

// std
#include <cstdint>
#include <memory>
#include <vector>
#include <array>
#include <string>
#include <utility>
#include <cstddef>
#include <cstring>

// deps
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <nvrhi/d3d12.h>
#include <nvrhi/validation.h>

// target
#include "suffer/rhi/d3d12/D3D12.h"
#include "Constants.h"

namespace {

std::string GetAdapterName(DXGI_ADAPTER_DESC const& aDesc)
{
    const size_t length = wcsnlen(aDesc.Description, _countof(aDesc.Description));

    std::string name;
    name.resize(length);
    WideCharToMultiByte(CP_UTF8, 0, aDesc.Description, static_cast<int>(length), name.data(), static_cast<int>(name.size()), nullptr, nullptr);

    return name;
}

}

namespace suffer::rhi::d3d12 {

D3D12GraphicsContext::D3D12GraphicsContext(const GraphicsContextDesc& desc)
    : IGraphicsContext{ desc }
{
}

D3D12GraphicsContext::~D3D12GraphicsContext()
{
    ReleaseRenderTargets();
    m_NvrhiDevice = nullptr;
    m_SwapChain = nullptr;

    for (HANDLE event : m_FrameFenceEvents)
    {
        if (event != nullptr)
        {
            CloseHandle(event);
        }
    }
    m_FrameFenceEvents.clear();

    m_FrameFence = nullptr;
    m_CopyQueue = nullptr;
    m_ComputeQueue = nullptr;
    m_GraphicsQueue = nullptr;
    m_Device = nullptr;
    m_DxgiAdapter = nullptr;
    m_DxgiFactory = nullptr;
}

std::unique_ptr<D3D12GraphicsContext> D3D12GraphicsContext::Create(suffer::platform::IWindow& window, const GraphicsContextDesc& desc)
{
    auto device = std::unique_ptr<D3D12GraphicsContext>{ new D3D12GraphicsContext{ desc } };
    if (!device->Init(window))
    {
        return nullptr;
    }
    return device;
}

bool D3D12GraphicsContext::Init(suffer::platform::IWindow& window)
{
    HRESULT hr = E_FAIL;

    if (m_Desc.EnableDebugRuntime)
    {
        nvrhi::RefCountPtr<ID3D12Debug> pDebug;
        hr = D3D12GetDebugInterface(IID_PPV_ARGS(&pDebug));

        if (SUCCEEDED(hr))
        {
            pDebug->EnableDebugLayer();
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "Cannot enable DX12 debug runtime, ID3D12Debug is not available.");
        }
    }

    if (m_Desc.EnableGPUValidation)
    {
        nvrhi::RefCountPtr<ID3D12Debug3> debugController3;
        hr = D3D12GetDebugInterface(IID_PPV_ARGS(&debugController3));

        if (SUCCEEDED(hr))
        {
            debugController3->SetEnableGPUBasedValidation(true);
        }
        else
        {
            SUFFER_LOG_WARN(D3D12LogCategory, "Cannot enable GPU-based validation, ID3D12Debug3 is not available.");
        }
    }

    hr = CreateDXGIFactory2(m_Desc.EnableDebugRuntime ? DXGI_CREATE_FACTORY_DEBUG : 0, IID_PPV_ARGS(&m_DxgiFactory));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "ERROR in CreateDXGIFactory2.\n"
            "For more info, get log from debug D3D runtime: (1) Install DX SDK, and enable Debug D3D from DX Control Panel Utility. (2) Install and start DbgView. (3) Try running the program again.");
        return false;
    }

    if (!CreateDevice())
    {
        return false;
    }

    if (!CreateSwapChain(window))
    {
        return false;
    }

    return true;
}

bool D3D12GraphicsContext::CreateDevice()
{
    HRESULT hr = E_FAIL;

    int adapterIndex = m_Desc.AdapterIndex;
    if (adapterIndex < 0)
    {
        adapterIndex = 0;
    }

    hr = m_DxgiFactory->EnumAdapterByGpuPreference(
        adapterIndex,
        DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
        IID_PPV_ARGS(&m_DxgiAdapter));

    if (FAILED(hr))
    {
        if (adapterIndex == 0)
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "Cannot find any DXGI adapters in the system.");
        }
        else
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "The specified DXGI adapter {} does not exist.", adapterIndex);
        }

        return false;
    }

    {
        DXGI_ADAPTER_DESC aDesc;
        m_DxgiAdapter->GetDesc(&aDesc);
        m_RendererString = GetAdapterName(aDesc);
    }

    hr = D3D12CreateDevice(
        m_DxgiAdapter,
        D3D_FEATURE_LEVEL_12_2,
        IID_PPV_ARGS(&m_Device));

    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "D3D12CreateDevice failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    if (m_Desc.EnableDebugRuntime)
    {
        nvrhi::RefCountPtr<ID3D12InfoQueue> pInfoQueue;
        m_Device->QueryInterface(&pInfoQueue);

        if (pInfoQueue)
        {
#ifdef _DEBUG
            if (m_Desc.EnableWarningsAsErrors)
            {
                pInfoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
            }

            pInfoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
            pInfoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
#endif
            std::array<D3D12_MESSAGE_ID, 6> disableMessageIDs
            {
                D3D12_MESSAGE_ID_CLEARDEPTHSTENCILVIEW_MISMATCHINGCLEARVALUE,
                D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE,
                D3D12_MESSAGE_ID_COMMAND_LIST_STATIC_DESCRIPTOR_RESOURCE_DIMENSION_MISMATCH, // m_Descriptor validation doesn't understand acceleration structures
                D3D12_MESSAGE_ID_CREATERESOURCE_STATE_IGNORED, // NGX currently generates benign resource creation warnings
                D3D12_MESSAGE_ID_NON_OPTIMAL_BARRIER_ONLY_EXECUTE_COMMAND_LISTS, // NVRHI cannot track if a command list only contains barriers when the barriers are submitted
                D3D12_MESSAGE_ID_NON_RETAIL_SHADER_MODEL_WONT_VALIDATE,
            };

            D3D12_INFO_QUEUE_FILTER filter = {};
            filter.DenyList.pIDList = disableMessageIDs.data();
            filter.DenyList.NumIDs = static_cast<UINT>(disableMessageIDs.size());
            pInfoQueue->AddStorageFilterEntries(&filter);
        }
    }

    D3D12_COMMAND_QUEUE_DESC queueDesc;
    ZeroMemory(&queueDesc, sizeof(queueDesc));
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.NodeMask = 1;
    hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_GraphicsQueue));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }
    m_GraphicsQueue->SetName(L"Graphics Queue");


    if (m_Desc.EnableComputeQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
        hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_ComputeQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_ComputeQueue->SetName(L"Compute Queue");
    }

    if (m_Desc.EnableCopyQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COPY;
        hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_CopyQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_CopyQueue->SetName(L"Copy Queue");
    }

    nvrhi::d3d12::DeviceDesc deviceDesc;
    deviceDesc.errorCB = m_Desc.MessageCallback ? m_Desc.MessageCallback : &DefaultMessageCallback::GetInstance();
    deviceDesc.pDevice = m_Device;
    deviceDesc.pGraphicsCommandQueue = m_GraphicsQueue;
    deviceDesc.pComputeCommandQueue = m_ComputeQueue;
    deviceDesc.pCopyCommandQueue = m_CopyQueue;
    deviceDesc.logBufferLifetime = m_Desc.LogBufferLifetime;
    deviceDesc.enableHeapDirectlyIndexed = m_Desc.EnableHeapDirectlyIndexed;

    m_NvrhiDevice = nvrhi::d3d12::createDevice(deviceDesc);

    if (m_Desc.EnableNvrhiValidationLayer)
    {
        m_NvrhiDevice = nvrhi::validation::createValidationLayer(m_NvrhiDevice);
    }

    return true;
}

bool D3D12GraphicsContext::CreateSwapChain(suffer::platform::IWindow& window)
{
    const suffer::platform::WindowHandle& handle = window.GetWindowHandle();
    m_HWND = reinterpret_cast<HWND>(handle.NativeWindow);

    HRESULT hr = E_FAIL;

    RECT clientRect;
    GetClientRect(m_HWND, &clientRect);
    const UINT width = clientRect.right - clientRect.left;
    const UINT height = clientRect.bottom - clientRect.top;

    ZeroMemory(&m_SwapChainDesc, sizeof(m_SwapChainDesc));
    m_SwapChainDesc.Width = width;
    m_SwapChainDesc.Height = height;
    m_SwapChainDesc.SampleDesc.Count = m_Desc.SwapChainSampleCount;
    m_SwapChainDesc.SampleDesc.Quality = m_Desc.SwapChainSampleQuality;
    m_SwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    m_SwapChainDesc.BufferCount = m_Desc.SwapChainBufferCount;
    m_SwapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    m_SwapChainDesc.Flags = 0;

    // Special processing for sRGB swap chain formats.
    // DXGI will not create a swap chain with an sRGB format, but its contents will be interpreted as sRGB.
    // So we need to use a non-sRGB format here, but store the true sRGB format for later framebuffer creation.
    switch (m_Desc.SwapChainFormat)
    {
    case nvrhi::Format::SRGBA8_UNORM:
        m_SwapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        break;
    case nvrhi::Format::SBGRA8_UNORM:
        m_SwapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        break;
    default:
        m_SwapChainDesc.Format = nvrhi::d3d12::convertFormat(m_Desc.SwapChainFormat);
        break;
    }

    BOOL supported = 0;
    if (SUCCEEDED(m_DxgiFactory->CheckFeatureSupport(
        DXGI_FEATURE_PRESENT_ALLOW_TEARING,
        &supported,
        sizeof(supported))))
    {
        m_TearingSupported = (supported != 0);
    }

    if (m_TearingSupported)
    {
        m_SwapChainDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
    }

    m_FullScreenDesc = {};
    m_FullScreenDesc.RefreshRate.Numerator = m_Desc.RefreshRate;
    m_FullScreenDesc.RefreshRate.Denominator = 1;
    m_FullScreenDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE;
    m_FullScreenDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    m_FullScreenDesc.Windowed = TRUE; // DXGI always windowed; fullscreen handled by GLFW

    nvrhi::RefCountPtr<IDXGISwapChain1> pSwapChain1;
    hr = m_DxgiFactory->CreateSwapChainForHwnd(m_GraphicsQueue, m_HWND, &m_SwapChainDesc, &m_FullScreenDesc, nullptr, &pSwapChain1);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateSwapChainForHwnd failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    hr = pSwapChain1->QueryInterface(IID_PPV_ARGS(&m_SwapChain));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "QueryInterface(IDXGISwapChain3) failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    m_DxgiFactory->MakeWindowAssociation(m_HWND, DXGI_MWA_NO_ALT_ENTER);

    if (!CreateRenderTargets())
    {
        return false;
    }

    hr = m_Device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_FrameFence));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateFence failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    for (UINT bufferIndex = 0; bufferIndex < m_SwapChainDesc.BufferCount; bufferIndex++)
    {
        m_FrameFenceEvents.push_back(CreateEvent(nullptr, false, true, nullptr));
    }

    return true;
}

bool D3D12GraphicsContext::CreateRenderTargets()
{
    m_SwapChainBuffers.resize(m_SwapChainDesc.BufferCount);
    m_RhiSwapChainBuffers.resize(m_SwapChainDesc.BufferCount);

    for (UINT n = 0; n < m_SwapChainDesc.BufferCount; n++)
    {
        const HRESULT hr = m_SwapChain->GetBuffer(n, IID_PPV_ARGS(&m_SwapChainBuffers[n]));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "GetBuffer failed, error code = {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }

        nvrhi::TextureDesc textureDesc;
        textureDesc.width = m_Desc.BackBufferWidth;
        textureDesc.height = m_Desc.BackBufferHeight;
        textureDesc.sampleCount = m_Desc.SwapChainSampleCount;
        textureDesc.sampleQuality = m_Desc.SwapChainSampleQuality;
        textureDesc.format = m_Desc.SwapChainFormat;
        textureDesc.debugName = "SwapChainBuffer";
        textureDesc.isRenderTarget = true;
        textureDesc.isUAV = false;
        textureDesc.initialState = nvrhi::ResourceStates::Present;
        textureDesc.keepInitialState = true;

        m_RhiSwapChainBuffers[n] = m_NvrhiDevice->createHandleForNativeTexture(nvrhi::ObjectTypes::D3D12_Resource, nvrhi::Object(m_SwapChainBuffers[n]), textureDesc);
    }

    return true;
}

void D3D12GraphicsContext::ReleaseRenderTargets()
{
    if (m_NvrhiDevice)
    {
        // Make sure that all frames have finished rendering
        m_NvrhiDevice->waitForIdle();

        // Release all in-flight references to the render targets
        m_NvrhiDevice->runGarbageCollection();
    }

    // Set the events so that WaitForSingleObject in OneFrame will not hang later
    for (HANDLE e : m_FrameFenceEvents)
    {
        SetEvent(e);
    }

    // Release the old buffers because ResizeBuffers requires that
    m_RhiSwapChainBuffers.clear();
    m_SwapChainBuffers.clear();
}

bool D3D12GraphicsContext::EnumerateAdapters(std::vector<rhi::AdapterInfo>& outAdapters)
{
    if (!m_DxgiFactory)
    {
        return false;
    }

    outAdapters.clear();

    while (true)
    {
        nvrhi::RefCountPtr<IDXGIAdapter> adapter;
        HRESULT hr = m_DxgiFactory->EnumAdapterByGpuPreference(
            static_cast<uint32_t>(outAdapters.size()),
            DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
            IID_PPV_ARGS(&adapter));

        if (FAILED(hr))
        {
            return true;
        }

        DXGI_ADAPTER_DESC desc;
        hr = adapter->GetDesc(&desc);
        if (FAILED(hr))
        {
            return false;
        }

        AdapterInfo adapterInfo;

        adapterInfo.Name = GetAdapterName(desc);
        adapterInfo.VendorID = desc.VendorId;
        adapterInfo.DeviceID = desc.DeviceId;
        adapterInfo.DedicatedVideoMemory = desc.DedicatedVideoMemory;

        AdapterInfo::LUID luid;
        static_assert(luid.size() == sizeof(desc.AdapterLuid));
        memcpy(luid.data(), &desc.AdapterLuid, luid.size());
        adapterInfo.Luid = luid;

        outAdapters.push_back(std::move(adapterInfo));
    }
}

bool D3D12GraphicsContext::BeginFrame()
{
    auto bufferIndex = m_SwapChain->GetCurrentBackBufferIndex();

    WaitForSingleObject(m_FrameFenceEvents[bufferIndex], INFINITE);

    return true;
}

bool D3D12GraphicsContext::EndFrame()
{
    auto bufferIndex = m_SwapChain->GetCurrentBackBufferIndex();

    UINT presentFlags = 0;
    if (!m_VSyncEnabled && m_FullScreenDesc.Windowed && m_TearingSupported)
    {
        presentFlags |= DXGI_PRESENT_ALLOW_TEARING;
    }

    const HRESULT hr = m_SwapChain->Present(m_VSyncEnabled ? 1 : 0, presentFlags);

    m_FrameFence->SetEventOnCompletion(m_FrameCount, m_FrameFenceEvents[bufferIndex]);
    m_GraphicsQueue->Signal(m_FrameFence, m_FrameCount);
    m_NvrhiDevice->runGarbageCollection();
    m_FrameCount++;
    return SUCCEEDED(hr);
}

std::unique_ptr<IGraphicsContext> CreateGraphicsContext(suffer::platform::IWindow& window, const GraphicsContextDesc& desc)
{
    return D3D12GraphicsContext::Create(window, desc);
}

}
