#pragma once

// std
#include <memory>

// deps
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
// windows / com
#include <windows.h>
// directx 12
#include <directx/d3d12.h>
#include <dxgi1_6.h>

namespace suffer::rhi::d3d12 {

class D3D12GraphicsContext final : public IGraphicsContext
{
private:
    nvrhi::RefCountPtr<IDXGIFactory6>               m_DxgiFactory;
    nvrhi::RefCountPtr<ID3D12Device>                m_Device;
    nvrhi::RefCountPtr<ID3D12CommandQueue>          m_GraphicsQueue;
    nvrhi::RefCountPtr<ID3D12CommandQueue>          m_ComputeQueue;
    nvrhi::RefCountPtr<ID3D12CommandQueue>          m_CopyQueue;
    nvrhi::RefCountPtr<IDXGISwapChain3>             m_SwapChain;
    DXGI_SWAP_CHAIN_DESC1                           m_SwapChainDesc{};
    DXGI_SWAP_CHAIN_FULLSCREEN_DESC                 m_FullScreenDesc{};
    nvrhi::RefCountPtr<IDXGIAdapter>                m_DxgiAdapter;
    HWND                                            m_HWND = nullptr;
    bool                                            m_TearingSupported = false;

    std::vector<nvrhi::RefCountPtr<ID3D12Resource>> m_SwapChainBuffers;
    std::vector<nvrhi::TextureHandle>               m_RhiSwapChainBuffers;
    nvrhi::RefCountPtr<ID3D12Fence>                 m_FrameFence;
    std::vector<HANDLE>                             m_FrameFenceEvents;

    UINT64                                          m_FrameCount = 1;

    nvrhi::DeviceHandle                             m_NvrhiDevice;

    std::string                                     m_RendererString;

    bool                                            m_VSyncEnabled = false;

public:
    [[nodiscard]] static std::unique_ptr<D3D12GraphicsContext> Create(suffer::platform::IWindow& window, const GraphicsContextDesc& desc);

    ~D3D12GraphicsContext() override;

    D3D12GraphicsContext(const D3D12GraphicsContext&) = delete;
    D3D12GraphicsContext& operator=(const D3D12GraphicsContext&) = delete;
    D3D12GraphicsContext(D3D12GraphicsContext&&) = delete;
    D3D12GraphicsContext& operator=(D3D12GraphicsContext&&) = delete;

    bool EnumerateAdapters(std::vector<rhi::AdapterInfo>& outAdapters) override;

    [[nodiscard]] nvrhi::GraphicsAPI GetGraphicsAPI() const noexcept override { return nvrhi::GraphicsAPI::D3D12; }
    [[nodiscard]] nvrhi::IDevice* GetDevice() noexcept override { return m_NvrhiDevice; }
    [[nodiscard]] std::string_view GetRendererString() const noexcept override { return m_RendererString; }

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
    D3D12GraphicsContext(const GraphicsContextDesc& desc);
    [[nodiscard]] bool Init(suffer::platform::IWindow& window);
    [[nodiscard]] bool CreateDevice();
    [[nodiscard]] bool CreateSwapChain(suffer::platform::IWindow& window);
    [[nodiscard]] bool CreateRenderTargets();
    void ReleaseRenderTargets();
};

}
