#pragma once

// std
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/EventBus.h>
#include <suffer/core/EventScope.h>
#include <suffer/core/Events.h>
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
#include <directx-dxc/dxcapi.h>

namespace suffer::rhi::d3d12 {

class D3D12RenderDevice final : public RenderDevice
{
private:
    // D3D12
    nvrhi::RefCountPtr<IDXGIFactory6> m_dxgiFactory{ nullptr };
    nvrhi::RefCountPtr<IDXGIAdapter> m_dxgiAdapter{ nullptr };
    nvrhi::RefCountPtr<ID3D12Device> m_device{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_graphicsQueue{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_computeQueue{ nullptr };
    nvrhi::RefCountPtr<ID3D12CommandQueue> m_copyQueue{ nullptr };

    // Fence
    nvrhi::RefCountPtr<ID3D12Fence> m_frameFence;
    std::vector<HANDLE> m_frameFenceEvents;

    // Swap Chain
    nvrhi::RefCountPtr<IDXGISwapChain3> m_swapChain{ nullptr };
    uint32_t m_windowId{ 0 };
    HWND m_hwnd{ nullptr };
    DXGI_SWAP_CHAIN_DESC1 m_swapChainDesc{};
    DXGI_SWAP_CHAIN_FULLSCREEN_DESC m_fullScreenDesc{};
    bool m_tearingSupported{ false };

    // NVRHI
    nvrhi::DeviceHandle m_nvrhiDevice{ nullptr };

    // Render Targets
    std::vector<nvrhi::RefCountPtr<ID3D12Resource>> m_swapChainBuffers;
    std::vector<nvrhi::TextureHandle> m_rhiSwapChainBuffers;
    std::vector<nvrhi::FramebufferHandle> m_swapChainFramebuffers;

    // Constant Properties
    std::string m_rendererName;

    // Properties
    RenderDeviceDesc m_desc{};

    // Fields
    core::EventScope m_events;

    UINT64 m_frameCount{ 1 };

    bool m_resizePending{ false };
    uint32_t m_pendingWidth{ 0 };
    uint32_t m_pendingHeight{ 0 };
    bool m_windowVisible{ true };
    bool m_minimized{ false };

public:
    [[nodiscard]] static core::Scope<D3D12RenderDevice> create(const RenderDeviceDesc& desc, platform::IWindow& window, core::EventBus& eventBus);

    ~D3D12RenderDevice() override;

    D3D12RenderDevice(const D3D12RenderDevice&) = delete;
    D3D12RenderDevice& operator=(const D3D12RenderDevice&) = delete;
    D3D12RenderDevice(D3D12RenderDevice&&) = delete;
    D3D12RenderDevice& operator=(D3D12RenderDevice&&) = delete;

    [[nodiscard]] const RenderDeviceDesc& getDesc() const noexcept override { return m_desc; }
    [[nodiscard]] nvrhi::GraphicsAPI getGraphicsAPI() const noexcept override { return nvrhi::GraphicsAPI::D3D12; }
    [[nodiscard]] std::string_view getRendererName() const noexcept override { return m_rendererName; }
    [[nodiscard]] nvrhi::IDevice* getDevice() noexcept override { return m_nvrhiDevice.Get(); }

    [[nodiscard]] bool vsyncEnabled() const noexcept override { return m_desc.vsyncEnabled; }
    void setVSync(bool enabled) noexcept override { m_desc.vsyncEnabled = enabled; }

    [[nodiscard]] std::uint32_t getBackBufferCount() const noexcept override
    {
        return static_cast<std::uint32_t>(m_desc.swapChainBufferCount);
    }

    [[nodiscard]] std::uint32_t getCurrentBackBufferIndex() const noexcept override
    {
        return m_swapChain->GetCurrentBackBufferIndex();
    }

    [[nodiscard]] nvrhi::ITexture* getBackBuffer(std::uint32_t index) noexcept override
    {
        return index < m_rhiSwapChainBuffers.size() ? m_rhiSwapChainBuffers[index].Get() : nullptr;
    }

    [[nodiscard]] nvrhi::ITexture* getCurrentBackBuffer() noexcept override
    {
        return getBackBuffer(getCurrentBackBufferIndex());
    }

    [[nodiscard]] nvrhi::IFramebuffer* getFramebuffer(std::uint32_t index) noexcept override
    {
        return index < m_swapChainFramebuffers.size() ? m_swapChainFramebuffers[index].Get() : nullptr;
    }

    [[nodiscard]] nvrhi::IFramebuffer* getCurrentFramebuffer() noexcept override
    {
        return getFramebuffer(getCurrentBackBufferIndex());
    }

    [[nodiscard]] bool beginFrame() override;
    [[nodiscard]] bool endFrame() override;

private:
    explicit D3D12RenderDevice(const RenderDeviceDesc& desc, core::EventBus& bus);
    [[nodiscard]] bool init(platform::IWindow& window);
    [[nodiscard]] bool createAdapter();
    [[nodiscard]] bool createDevice();
    [[nodiscard]] bool createCommandQueues();
    [[nodiscard]] bool createNvrhiDevice();
    [[nodiscard]] bool createFence();
    [[nodiscard]] bool createSwapChain(platform::IWindow& window);
    [[nodiscard]] bool createRenderTargets();
    void releaseRenderTargets();

    //------------------------------------------------------------------------------
    // Private
    //------------------------------------------------------------------------------
    [[nodiscard]] bool resizeSwapChain();

    //------------------------------------------------------------------------------
    // Events
    //------------------------------------------------------------------------------
    void onResize(const core::WindowResizeEvent& event);
    void onMinimized(const core::WindowMinimizedEvent& event);
};

}
