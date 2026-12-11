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

std::string GetAdapterName(const DXGI_ADAPTER_DESC& aDesc)
{
    const size_t length = wcsnlen(static_cast<LPCWCH>(aDesc.Description), _countof(aDesc.Description));

    std::string name;
    name.resize(length);
    WideCharToMultiByte(CP_UTF8, 0, static_cast<LPCWCH>(aDesc.Description), static_cast<int>(length), name.data(), static_cast<int>(name.size()), nullptr, nullptr);

    return name;
}

}

namespace suffer::rhi::d3d12 {

core::Scope<RenderDevice> CreateRenderDevice(suffer::platform::IWindow& window, const RenderDeviceDesc& desc)
{
    return D3D12RenderDevice::Create(window, desc);
}

D3D12RenderDevice::~D3D12RenderDevice()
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

core::Scope<D3D12RenderDevice> D3D12RenderDevice::Create(suffer::platform::IWindow& window, const RenderDeviceDesc& desc)
{
    auto device = core::Scope<D3D12RenderDevice>{ new D3D12RenderDevice{} };
    if (!device->Init(window, desc))
    {
        return nullptr;
    }
    return device;
}

bool D3D12RenderDevice::Init(suffer::platform::IWindow& window, const RenderDeviceDesc& desc)
{
    m_VSyncEnabled = desc.VSyncEnabled;

    HRESULT hr = E_FAIL;
    UINT factoryFlags = 0;

    if (desc.EnableDebugRuntime)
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

    if (desc.EnableGPUValidation)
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

    hr = CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(&m_DxgiFactory));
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

    if (!CreateAdapter(desc))
    {
        return false;
    }

    if (!CreateDevice(desc))
    {
        return false;
    }

    if (!CreateSwapChain(window, desc))
    {
        return false;
    }

    if (!CreateFence(desc))
    {
        return false;
    }

    return true;
}

bool D3D12RenderDevice::CreateAdapter(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;
    const int adapterIndex = std::max(desc.AdapterIndex, 0);

    hr = m_DxgiFactory->EnumAdapterByGpuPreference(
        static_cast<UINT>(adapterIndex),
        DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
        IID_PPV_ARGS(&m_DxgiAdapter));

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
    hr = m_DxgiAdapter->GetDesc(&aDesc);
    if (SUCCEEDED(hr))
    {
        m_RendererName = GetAdapterName(aDesc);
    }
    else
    {
        SUFFER_LOG_WARN(D3D12LogCategory, "GetDesc failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        m_RendererName = "???";
    }

    return true;
}

bool D3D12RenderDevice::CreateDevice(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    hr = D3D12CreateDevice(m_DxgiAdapter, D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&m_Device));

    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "D3D12CreateDevice failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    if (desc.EnableDebugRuntime)
    {
        nvrhi::RefCountPtr<ID3D12InfoQueue> infoQueue;
        m_Device->QueryInterface(&infoQueue);

        if (infoQueue)
        {
#ifdef _DEBUG
            if (desc.TreatWarningsAsErrors)
            {
                infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, true);
            }

            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, true);
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, true);
#endif
        }
    }

    if (!CreateCommandQueues(desc))
    {
        return false;
    }

    if (!CreateNvrhiDevice(desc))
    {
        return false;
    }

    return true;
}

bool D3D12RenderDevice::CreateCommandQueues(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    D3D12_COMMAND_QUEUE_DESC queueDesc;
    ZeroMemory(&queueDesc, sizeof(queueDesc));
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Priority = 0;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queueDesc.NodeMask = 1;

    hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_GraphicsQueue));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }
    m_GraphicsQueue->SetName(L"Graphics Queue");

    if (desc.EnableComputeQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
        hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_ComputeQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_ComputeQueue->SetName(L"Compute Queue");
    }

    if (desc.EnableCopyQueue)
    {
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_COPY;
        hr = m_Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_CopyQueue));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "CreateCommandQueue failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }
        m_CopyQueue->SetName(L"Copy Queue");
    }

    return true;
}

bool D3D12RenderDevice::CreateNvrhiDevice(const RenderDeviceDesc& desc)
{
    nvrhi::d3d12::DeviceDesc deviceDesc{};
    deviceDesc.errorCB = desc.MessageCallback ? desc.MessageCallback : &DefaultMessageCallback::GetInstance();
    deviceDesc.pDevice = m_Device;
    deviceDesc.pGraphicsCommandQueue = m_GraphicsQueue;
    deviceDesc.pComputeCommandQueue = m_ComputeQueue;
    deviceDesc.pCopyCommandQueue = m_CopyQueue;
    deviceDesc.enableHeapDirectlyIndexed = desc.EnableHeapDirectlyIndexed;
    deviceDesc.logBufferLifetime = desc.LogBufferLifetime;

    m_NvrhiDevice = nvrhi::d3d12::createDevice(deviceDesc);
    if (!m_NvrhiDevice)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "nvrhi::d3d12::createDevice failed.");
        return false;
    }

    if (desc.EnableNvrhiValidationLayer)
    {
        m_NvrhiDevice = nvrhi::validation::createValidationLayer(m_NvrhiDevice);
    }

    if (!m_NvrhiDevice)
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "nvrhi::validation::createValidationLayer failed.");
        return false;
    }

    return true;
}

bool D3D12RenderDevice::CreateSwapChain(suffer::platform::IWindow& window, const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    const suffer::platform::WindowHandle& handle = window.GetWindowHandle();
    m_HWND = static_cast<HWND>(handle.NativeWindow);

    ZeroMemory(&m_SwapChainDesc, sizeof(m_SwapChainDesc));
    m_SwapChainDesc.Width = static_cast<UINT>(desc.BackBufferWidth);
    m_SwapChainDesc.Height = static_cast<UINT>(desc.BackBufferHeight);
    // Special processing for sRGB swap chain formats.
    // DXGI will not create a swap chain with an sRGB format, but its contents will be interpreted as sRGB.
    // So we need to use a non-sRGB format here, but store the true sRGB format for later framebuffer creation.
    switch (desc.SwapChainFormat)
    {
    case nvrhi::Format::SRGBA8_UNORM:
        m_SwapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        break;
    case nvrhi::Format::SBGRA8_UNORM:
        m_SwapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        break;
    default:
        m_SwapChainDesc.Format = nvrhi::d3d12::convertFormat(desc.SwapChainFormat);
    }
    m_SwapChainDesc.Stereo = FALSE;
    m_SwapChainDesc.SampleDesc.Count = static_cast<UINT>(desc.SwapChainSampleCount);
    m_SwapChainDesc.SampleDesc.Quality = static_cast<UINT>(desc.SwapChainSampleQuality);
    m_SwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    m_SwapChainDesc.BufferCount = static_cast<UINT>(desc.SwapChainBufferCount);
    m_SwapChainDesc.Scaling = DXGI_SCALING_STRETCH;
    m_SwapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    m_SwapChainDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    m_SwapChainDesc.Flags = 0;

    BOOL supported = FALSE;
    if (SUCCEEDED(m_DxgiFactory->CheckFeatureSupport(
        DXGI_FEATURE_PRESENT_ALLOW_TEARING,
        &supported,
        sizeof(supported))))
    {
        m_TearingSupported = (supported != FALSE);
    }

    if (m_TearingSupported)
    {
        m_SwapChainDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
    }

    ZeroMemory(&m_FullScreenDesc, sizeof(m_FullScreenDesc));
    m_FullScreenDesc.RefreshRate.Numerator = static_cast<UINT>(desc.RefreshRate);
    m_FullScreenDesc.RefreshRate.Denominator = 1;
    m_FullScreenDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE;
    m_FullScreenDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    m_FullScreenDesc.Windowed = TRUE; // DXGI always windowed; fullscreen handled by SDL

    nvrhi::RefCountPtr<IDXGISwapChain1> swapChain1;
    hr = m_DxgiFactory->CreateSwapChainForHwnd(m_GraphicsQueue, m_HWND, &m_SwapChainDesc, &m_FullScreenDesc, nullptr, &swapChain1);
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateSwapChainForHwnd failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    hr = swapChain1->QueryInterface(IID_PPV_ARGS(&m_SwapChain));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "QueryInterface(IDXGISwapChain3) failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    m_DxgiFactory->MakeWindowAssociation(m_HWND, DXGI_MWA_NO_ALT_ENTER);

    return CreateRenderTargets(desc);
}

bool D3D12RenderDevice::CreateRenderTargets(const RenderDeviceDesc& desc)
{
    HRESULT hr = E_FAIL;

    m_SwapChainBuffers.resize(m_SwapChainDesc.BufferCount);
    m_RhiSwapChainBuffers.resize(m_SwapChainDesc.BufferCount);

    for (UINT i = 0; i < m_SwapChainDesc.BufferCount; ++i)
    {
        hr = m_SwapChain->GetBuffer(i, IID_PPV_ARGS(&m_SwapChainBuffers[i]));
        if (FAILED(hr))
        {
            SUFFER_LOG_ERROR(D3D12LogCategory, "GetBuffer failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
            return false;
        }

        nvrhi::TextureDesc textureDesc{};
        textureDesc.width = static_cast<uint32_t>(m_SwapChainDesc.Width);
        textureDesc.height = static_cast<uint32_t>(m_SwapChainDesc.Height);
        textureDesc.sampleCount = m_SwapChainDesc.SampleDesc.Count;
        textureDesc.sampleQuality = m_SwapChainDesc.SampleDesc.Quality;
        textureDesc.format = desc.SwapChainFormat;
        textureDesc.debugName = "SwapChainBuffer";
        textureDesc.isRenderTarget = true;
        textureDesc.isUAV = false;
        textureDesc.initialState = nvrhi::ResourceStates::Present;
        textureDesc.keepInitialState = true;

        m_RhiSwapChainBuffers[i] = m_NvrhiDevice->createHandleForNativeTexture(
            nvrhi::ObjectTypes::D3D12_Resource,
            nvrhi::Object(m_SwapChainBuffers[i]),
            textureDesc);
    }

    return true;
}

bool D3D12RenderDevice::CreateFence(const RenderDeviceDesc& desc)
{
    const HRESULT hr = m_Device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_FrameFence));
    if (FAILED(hr))
    {
        SUFFER_LOG_ERROR(D3D12LogCategory, "CreateFence failed with error code: {:#010x}", static_cast<std::uint32_t>(hr));
        return false;
    }

    for (UINT bufferIndex = 0; bufferIndex < desc.SwapChainBufferCount; bufferIndex++)
    {
        m_FrameFenceEvents.push_back(CreateEvent(nullptr, false, true, nullptr));
    }

    return true;
}

void D3D12RenderDevice::ReleaseRenderTargets()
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

bool D3D12RenderDevice::BeginFrame()
{
    auto bufferIndex = m_SwapChain->GetCurrentBackBufferIndex();

    WaitForSingleObject(m_FrameFenceEvents[bufferIndex], INFINITE);

    return true;
}

bool D3D12RenderDevice::EndFrame()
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

}
