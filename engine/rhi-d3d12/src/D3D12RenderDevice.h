#pragma once

// std
#include <memory>
#include <string>
#include <vector>

// deps
#include <suffer/core/Core.h>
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

namespace suffer::rhi::d3d12 {

class D3D12RenderDevice final : public RenderDevice
{
public:
    [[nodiscard]] static core::Scope<D3D12RenderDevice> Create(suffer::platform::IWindow& window, const RenderDeviceDesc& desc);

    ~D3D12RenderDevice() override;

    D3D12RenderDevice(const D3D12RenderDevice&) = delete;
    D3D12RenderDevice& operator=(const D3D12RenderDevice&) = delete;
    D3D12RenderDevice(D3D12RenderDevice&&) = delete;
    D3D12RenderDevice& operator=(D3D12RenderDevice&&) = delete;

    [[nodiscard]] nvrhi::GraphicsAPI GetGraphicsAPI() const noexcept override { return nvrhi::GraphicsAPI::D3D12; }
    [[nodiscard]] std::string_view GetRendererName() const noexcept override { return m_RendererName; };
    [[nodiscard]] nvrhi::IDevice* GetDevice() noexcept override { return m_NvrhiDevice; }


    [[nodiscard]] bool VSyncEnabled() const noexcept override { return m_VSyncEnabled; }
    void SetVSync(bool enabled) noexcept override { m_VSyncEnabled = enabled; }

    [[nodiscard]] std::uint32_t GetBackBufferCount() const noexcept override
    {
        return static_cast<std::uint32_t>(m_RhiSwapChainBuffers.size());
    }

    [[nodiscard]] std::uint32_t GetCurrentBackBufferIndex() const noexcept override
    {
        return m_SwapChain->GetCurrentBackBufferIndex();
    }

    [[nodiscard]] nvrhi::ITexture* GetBackBuffer(std::uint32_t index) noexcept override
    {
        return index < m_RhiSwapChainBuffers.size() ? m_RhiSwapChainBuffers[index].Get() : nullptr;
    }

    [[nodiscard]] nvrhi::ITexture* GetCurrentBackBuffer() noexcept override
    {
        return GetBackBuffer(GetCurrentBackBufferIndex());
    }

    [[nodiscard]] bool BeginFrame() override;
    [[nodiscard]] bool EndFrame() override;

private:
    D3D12RenderDevice() = default;
    [[nodiscard]] bool Init(suffer::platform::IWindow& window, const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateAdapter(const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateDevice(const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateCommandQueues(const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateNvrhiDevice(const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateSwapChain(suffer::platform::IWindow& window, const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateRenderTargets(const RenderDeviceDesc& desc);
    [[nodiscard]] bool CreateFence(const RenderDeviceDesc& desc);
    void ReleaseRenderTargets();

private:
    // D3D12
    nvrhi::RefCountPtr<IDXGIFactory6> m_DxgiFactory{ nullptr };
    nvrhi::RefCountPtr<IDXGIAdapter> m_DxgiAdapter{ nullptr };
    nvrhi::RefCountPtr<ID3D12Device> m_Device{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_GraphicsQueue{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_ComputeQueue{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_CopyQueue{ nullptr };

    // Fence
    nvrhi::RefCountPtr<ID3D12Fence> m_FrameFence;
    std::vector<HANDLE> m_FrameFenceEvents;

    // Swap Chain
    nvrhi::RefCountPtr<IDXGISwapChain3> m_SwapChain{ nullptr };
    HWND m_HWND{ nullptr };
    DXGI_SWAP_CHAIN_DESC1 m_SwapChainDesc{};
    DXGI_SWAP_CHAIN_FULLSCREEN_DESC m_FullScreenDesc{};
    bool m_TearingSupported{ false };

    // NVRHI
    nvrhi::DeviceHandle m_NvrhiDevice{ nullptr };

    // Render Targets
    std::vector<nvrhi::RefCountPtr<ID3D12Resource>> m_SwapChainBuffers;
    std::vector<nvrhi::TextureHandle> m_RhiSwapChainBuffers;

    // Constant Properties
    std::string m_RendererName;

    // Properties
    bool m_VSyncEnabled = true;

    // Fields
    UINT64 m_FrameCount = 1;
};

}
