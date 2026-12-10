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

struct RenderDeviceDesc
{
    bool EnableDebugRuntime = false;
    bool EnableGPUValidation = false;
    bool TreatWarningsAsErrors = false;

    int AdapterIndex = -1;

    bool EnableComputeQueue = false;
    bool EnableCopyQueue = false;

    nvrhi::IMessageCallback* MessageCallback = nullptr; // По умолчанию DefaultMessageCallback
    bool EnableHeapDirectlyIndexed = false; // Включить современный HLSL SM 6.6 Bindless
    bool LogBufferLifetime = false; // Включить логирование создание/удаление каждого GPU-буфера
    bool EnableNvrhiValidationLayer = false; // Включить NVRHI валидатор

    uint32_t BackBufferWidth = 1280;
    uint32_t BackBufferHeight = 720;
    nvrhi::Format SwapChainFormat = nvrhi::Format::RGBA8_UNORM;
    uint32_t SwapChainSampleCount = 1;
    uint32_t SwapChainSampleQuality = 0;
    uint32_t SwapChainBufferCount = 3;
    uint32_t RefreshRate = 0;

    //nvrhi::Format DepthBufferFormat = nvrhi::Format::UNKNOWN;
    //std::uint32_t MaxFramesInFlight = 2;

    bool VSyncEnabled = true;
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

class RenderDevice
{
public:
    virtual ~RenderDevice() = default;
    RenderDevice(const RenderDevice&) = delete;
    RenderDevice& operator=(const RenderDevice&) = delete;
    RenderDevice(RenderDevice&&) noexcept = delete;
    RenderDevice& operator=(RenderDevice&&) noexcept = delete;

    [[nodiscard]] virtual nvrhi::GraphicsAPI GetGraphicsAPI() const noexcept = 0;
    [[nodiscard]] virtual std::string_view GetRendererName() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::IDevice* GetDevice() noexcept = 0;

    [[nodiscard]] virtual bool VSyncEnabled() const noexcept = 0;
    virtual void SetVSync(bool enabled) noexcept = 0;

    [[nodiscard]] virtual std::uint32_t GetBackBufferCount() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t GetCurrentBackBufferIndex() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* GetBackBuffer(std::uint32_t index) noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* GetCurrentBackBuffer() noexcept = 0;

    [[nodiscard]] virtual bool BeginFrame() = 0;
    [[nodiscard]] virtual bool EndFrame() = 0;

protected:
    RenderDevice() = default;
};

}
