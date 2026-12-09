#pragma once

// std
#include <cstdint>
#include <optional>
#include <array>
#include <vector>
#include <string>
#include <string_view>

// deps
#include <nvrhi/nvrhi.h>

namespace suffer::rhi {

struct DefaultMessageCallback final : public nvrhi::IMessageCallback
{
    static DefaultMessageCallback& GetInstance();
    void message(nvrhi::MessageSeverity severity, const char* messageText) override;
};

struct GraphicsContextDesc
{
    std::uint32_t BackBufferWidth = 1280;
    std::uint32_t BackBufferHeight = 720;
    uint32_t RefreshRate = 0;
    std::uint32_t SwapChainBufferCount = 3;
    nvrhi::Format SwapChainFormat = nvrhi::Format::RGBA8_UNORM;
    uint32_t SwapChainSampleCount = 1;
    uint32_t SwapChainSampleQuality = 0;

    nvrhi::Format DepthBufferFormat = nvrhi::Format::UNKNOWN;
    std::uint32_t MaxFramesInFlight = 2;

    bool EnableDebugRuntime = false;
    bool EnableGPUValidation = false;
    bool EnableWarningsAsErrors = false;
    bool EnableNvrhiValidationLayer = false;
    bool LogBufferLifetime = false;

    bool EnableComputeQueue = false;
    bool EnableCopyQueue = false;
    bool EnableHeapDirectlyIndexed = false;

    int AdapterIndex = -1;
    nvrhi::IMessageCallback* MessageCallback = nullptr;
};

struct AdapterInfo
{
    using UUID = std::array<uint8_t, 16>;
    using LUID = std::array<uint8_t, 8>;

    std::string Name;
    uint32_t VendorID = 0;
    uint32_t DeviceID = 0;
    uint64_t DedicatedVideoMemory = 0;

    std::optional<UUID> Uuid;
    std::optional<LUID> Luid;
};

class IGraphicsContext
{
public:
    virtual ~IGraphicsContext() = default;
    IGraphicsContext(const IGraphicsContext&) = delete;
    IGraphicsContext& operator=(const IGraphicsContext&) = delete;
    IGraphicsContext(IGraphicsContext&&) noexcept = delete;
    IGraphicsContext& operator=(IGraphicsContext&&) noexcept = delete;

    // Enumerates adapters or physical devices present in the system.
    virtual bool EnumerateAdapters(std::vector<AdapterInfo>& outAdapters) = 0;

    [[nodiscard]] virtual nvrhi::GraphicsAPI GetGraphicsAPI() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::IDevice* GetDevice() noexcept = 0;
    [[nodiscard]] virtual std::string_view GetRendererString() const noexcept = 0;

    [[nodiscard]] virtual std::uint32_t GetBackBufferCount() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t GetCurrentBackBufferIndex() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* GetBackBuffer(std::uint32_t index) noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* GetCurrentBackBuffer() noexcept = 0;

    [[nodiscard]] virtual bool BeginFrame() = 0;
    [[nodiscard]] virtual bool EndFrame() = 0;
    //virtual void Resize(std::uint32_t width, std::uint32_t height) = 0;
    //virtual void WaitForIdle() = 0;

protected:
    explicit IGraphicsContext(const GraphicsContextDesc& desc);

protected:
    GraphicsContextDesc m_Desc{};
};

}
