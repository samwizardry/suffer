#pragma once

// std
#include <cstdint>
#include <optional>
#include <array>
#include <vector>
#include <string>
#include <string_view>
#include <filesystem>

// deps
#include <nvrhi/nvrhi.h>

namespace suffer::rhi {

struct DefaultMessageCallback final : public nvrhi::IMessageCallback
{
    static DefaultMessageCallback& getInstance();
    void message(nvrhi::MessageSeverity severity, const char* messageText) override;
};

struct RenderDeviceDesc
{
    bool enableDebugRuntime = false;
    bool enableGPUValidation = false;
    bool treatWarningsAsErrors = false;

    int adapterIndex = -1;

    bool enableComputeQueue = false;
    bool enableCopyQueue = false;

    nvrhi::IMessageCallback* messageCallback = nullptr; // По умолчанию DefaultMessageCallback
    bool enableHeapDirectlyIndexed = false; // Включить современный HLSL SM 6.6 Bindless
    bool logBufferLifetime = false; // Включить логирование создание/удаление каждого GPU-буфера
    bool enableNvrhiValidationLayer = false; // Включить NVRHI валидатор

    uint32_t backBufferWidth = 1280;
    uint32_t backBufferHeight = 720;
    nvrhi::Format swapChainFormat = nvrhi::Format::RGBA8_UNORM;
    uint32_t swapChainSampleCount = 1;
    uint32_t swapChainSampleQuality = 0;
    uint32_t swapChainBufferCount = 3;
    uint32_t refreshRate = 0;

    //std::uint32_t maxFramesInFlight = 2;

    bool vsyncEnabled = true;
};

struct AdapterInfo
{
    using UUID = std::array<uint8_t, 16>;
    using LUID = std::array<uint8_t, 8>;

    std::string name;
    uint32_t vendorId = 0;
    uint32_t deviceId = 0;
    uint64_t dedicatedVideoMemory = 0;

    std::optional<UUID> uuid;
    std::optional<LUID> luid;
};

class RenderDevice
{
public:
    virtual ~RenderDevice() = default;
    RenderDevice(const RenderDevice&) = delete;
    RenderDevice& operator=(const RenderDevice&) = delete;
    RenderDevice(RenderDevice&&) = delete;
    RenderDevice& operator=(RenderDevice&&) = delete;

    [[nodiscard]] virtual const RenderDeviceDesc& getDesc() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::GraphicsAPI getGraphicsAPI() const noexcept = 0;
    [[nodiscard]] virtual std::string_view getRendererName() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::IDevice* getDevice() noexcept = 0;

    [[nodiscard]] virtual bool vsyncEnabled() const noexcept = 0;
    virtual void setVSync(bool enabled) noexcept = 0;

    [[nodiscard]] virtual std::uint32_t getBackBufferCount() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t getCurrentBackBufferIndex() const noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* getBackBuffer(std::uint32_t index) noexcept = 0;
    [[nodiscard]] virtual nvrhi::ITexture* getCurrentBackBuffer() noexcept = 0;
    [[nodiscard]] virtual nvrhi::IFramebuffer* getFramebuffer(std::uint32_t index) noexcept = 0;
    [[nodiscard]] virtual nvrhi::IFramebuffer* getCurrentFramebuffer() noexcept = 0;

    [[nodiscard]] virtual bool beginFrame() = 0;
    [[nodiscard]] virtual bool endFrame() = 0;

protected:
    RenderDevice() = default;
};

struct ShaderHash {
    uint32_t flags;
    std::array<std::byte, 16> hashDigest;
};

struct CompiledShader
{
    std::vector<std::byte> bytecode;
    std::vector<std::byte> pdb;
    std::string pdbName;
    ShaderHash hash{};
};

// библиотеки шейдеров (костыль)
struct Shaders
{
    nvrhi::ShaderHandle colorVS;
    nvrhi::ShaderHandle colorPS;
};

// Не многопоточный, по 1 инстансу на поток
class IShaderCompiler
{
public:
    virtual ~IShaderCompiler() = default;
    IShaderCompiler(const IShaderCompiler&) = delete;
    IShaderCompiler& operator=(const IShaderCompiler&) = delete;
    IShaderCompiler(IShaderCompiler&&) = delete;
    IShaderCompiler& operator=(IShaderCompiler&&) = delete;

    [[nodiscard]] virtual bool compileShader(
        const std::filesystem::path& path,
        std::string_view entryPoint,
        std::string_view targetProfile,
        bool isDebug,
        CompiledShader& out) = 0;

    [[nodiscard]] virtual bool compileShader(
        const std::filesystem::path& path,
        const std::vector<std::string>& args,
        CompiledShader& out) = 0;

protected:
    IShaderCompiler() = default;
};

}
