#pragma once

// std
#include <cstdint>
#include <cmath>
#include <string>
#include <string_view>
#include <memory>
#include <vector>

// deps
#include <suffer/core/Core.h>

namespace suffer::rhi {

static constexpr uint32_t c_MaxRenderTargets = 8;
static constexpr uint32_t c_MaxViewports = 16;
static constexpr uint32_t c_MaxVertexAttributes = 16;
static constexpr uint32_t c_MaxBindingLayouts = 8;
static constexpr uint32_t c_MaxBindlessRegisterSpaces = 16;
static constexpr uint32_t c_MaxVolatileConstantBuffersPerLayout = 6;
static constexpr uint32_t c_MaxVolatileConstantBuffers = 32;
static constexpr uint32_t c_MaxPushConstantSize = 128; // D3D12: root signature is 256 bytes max., Vulkan: 128 bytes of push constants guaranteed
static constexpr uint32_t c_ConstantBufferOffsetSizeAlignment = 256; // Partially bound constant buffers must have offsets aligned to this and sizes multiple of this

//////////////////////////////////////////////////////////////////////////
// Basic Types
//////////////////////////////////////////////////////////////////////////

struct Color
{
    float R, G, B, A;

    Color() : R(0.f), G(0.f), B(0.f), A(0.f) {}
    Color(float c) : R(c), G(c), B(c), A(c) {}
    Color(float r, float g, float b, float a) : R(r), G(g), B(b), A(a) {}

    bool operator ==(const Color& b) const { return R == b.R && G == b.G && B == b.B && A == b.A; }
    bool operator !=(const Color& b) const { return !(*this == b); }
};

struct Viewport
{
public:
    float MinX, MaxX;
    float MinY, MaxY;
    float MinZ, MaxZ;

    Viewport() : MinX(0.f), MaxX(0.f), MinY(0.f), MaxY(0.f), MinZ(0.f), MaxZ(1.f) {}

    Viewport(float width, float height) : MinX(0.f), MaxX(width), MinY(0.f), MaxY(height), MinZ(0.f), MaxZ(1.f) {}

    Viewport(float minX, float maxX, float minY, float maxY, float minZ, float maxZ)
        : MinX(minX), MaxX(maxX), MinY(minY), MaxY(maxY), MinZ(minZ), MaxZ(maxZ)
    {
    }

    bool operator ==(const Viewport& b) const
    {
        return MinX == b.MinX
            && MinY == b.MinY
            && MinZ == b.MinZ
            && MaxX == b.MaxX
            && MaxY == b.MaxY
            && MaxZ == b.MaxZ;
    }
    bool operator !=(const Viewport& b) const { return !(*this == b); }

    [[nodiscard]] float Width() const { return MaxX - MinX; }
    [[nodiscard]] float Height() const { return MaxY - MinY; }
};

struct Rect
{
    int MinX, MaxX;
    int MinY, MaxY;

    Rect() : MinX(0), MaxX(0), MinY(0), MaxY(0) {}
    Rect(int width, int height) : MinX(0), MaxX(width), MinY(0), MaxY(height) {}
    Rect(int minX, int maxX, int minY, int maxY) : MinX(minX), MaxX(maxX), MinY(minY), MaxY(maxY) {}
    explicit Rect(const Viewport& viewport)
        : MinX(static_cast<int>(floorf(viewport.MinX)))
        , MaxX(static_cast<int>(ceilf(viewport.MaxX)))
        , MinY(static_cast<int>(floorf(viewport.MinY)))
        , MaxY(static_cast<int>(ceilf(viewport.MaxY)))
    {
    }

    bool operator ==(const Rect& b) const {
        return MinX == b.MinX && MinY == b.MinY && MaxX == b.MaxX && MaxY == b.MaxY;
    }
    bool operator !=(const Rect& b) const { return !(*this == b); }

    [[nodiscard]] int Width() const { return MaxX - MinX; }
    [[nodiscard]] int Height() const { return MaxY - MinY; }
};

enum class GraphicsAPI : uint8_t
{
    OpenGL = 1,
    D3D11 = 2,
    D3D12 = 3,
    Vulkan = 4
};

enum class Format : uint8_t
{
    UNKNOWN,

    R8_UINT,
    R8_SINT,
    R8_UNORM,
    R8_SNORM,
    RG8_UINT,
    RG8_SINT,
    RG8_UNORM,
    RG8_SNORM,
    R16_UINT,
    R16_SINT,
    R16_UNORM,
    R16_SNORM,
    R16_FLOAT,
    BGRA4_UNORM,
    B5G6R5_UNORM,
    B5G5R5A1_UNORM,
    RGBA8_UINT,
    RGBA8_SINT,
    RGBA8_UNORM,
    RGBA8_SNORM,
    BGRA8_UNORM,
    BGRX8_UNORM,
    SRGBA8_UNORM,
    SBGRA8_UNORM,
    SBGRX8_UNORM,
    R10G10B10A2_UNORM,
    R11G11B10_FLOAT,
    RG16_UINT,
    RG16_SINT,
    RG16_UNORM,
    RG16_SNORM,
    RG16_FLOAT,
    R32_UINT,
    R32_SINT,
    R32_FLOAT,
    RGBA16_UINT,
    RGBA16_SINT,
    RGBA16_FLOAT,
    RGBA16_UNORM,
    RGBA16_SNORM,
    RG32_UINT,
    RG32_SINT,
    RG32_FLOAT,
    RGB32_UINT,
    RGB32_SINT,
    RGB32_FLOAT,
    RGBA32_UINT,
    RGBA32_SINT,
    RGBA32_FLOAT,

    D16,
    D24S8,
    X24G8_UINT,
    D32,
    D32S8,
    X32G8_UINT,

    BC1_UNORM,
    BC1_UNORM_SRGB,
    BC2_UNORM,
    BC2_UNORM_SRGB,
    BC3_UNORM,
    BC3_UNORM_SRGB,
    BC4_UNORM,
    BC4_SNORM,
    BC5_UNORM,
    BC5_SNORM,
    BC6H_UFLOAT,
    BC6H_SFLOAT,
    BC7_UNORM,
    BC7_UNORM_SRGB,

    COUNT,
};

enum class FormatKind : uint8_t
{
    Integer,
    Normalized,
    Float,
    DepthStencil
};

struct FormatInfo
{
    Format format;
    const char* name;
    uint8_t bytesPerBlock;
    uint8_t blockSize;
    FormatKind kind;
    bool hasRed : 1;
    bool hasGreen : 1;
    bool hasBlue : 1;
    bool hasAlpha : 1;
    bool hasDepth : 1;
    bool hasStencil : 1;
    bool isSigned : 1;
    bool isSRGB : 1;
};

const FormatInfo& GetFormatInfo(Format format);

enum class FormatSupport : uint16_t
{
    None = 0,

    Buffer = 0x00000001,
    IndexBuffer = 0x00000002,
    VertexBuffer = 0x00000004,

    Texture = 0x00000008,
    DepthStencil = 0x00000010,
    RenderTarget = 0x00000020,
    Blendable = 0x00000040,

    ShaderLoad = 0x00000080,
    ShaderSample = 0x00000100,
    ShaderUavLoad = 0x00000200,
    ShaderUavStore = 0x00000400,
    ShaderAtomic = 0x00000800,
};

//////////////////////////////////////////////////////////////////////////
// Input layout
//////////////////////////////////////////////////////////////////////////

//struct VertexElement
//{
//    uint16_t SemanticIndex;
//    Format Format;
//};
//
//struct VertexLayout
//{
//    std::vector<VertexElement> Elements;
//};
//
//class IInputLayout
//{
//public:
//    virtual ~IInputLayout() = default;
//    IInputLayout(const IInputLayout&) = delete;
//    IInputLayout& operator=(const IInputLayout&) = delete;
//    IInputLayout(IInputLayout&&) = delete;
//    IInputLayout& operator=(IInputLayout&&) = delete;
//
//protected:
//    IInputLayout() = default;
//};

//////////////////////////////////////////////////////////////////////////
// Buffer
//////////////////////////////////////////////////////////////////////////

//struct BufferDesc
//{
//    uint64_t ByteSize = 0;
//    uint32_t StructStride = 0; // if non-zero it's structured
//};
//
//class IBuffer
//{
//public:
//    virtual ~IBuffer() = default;
//    IBuffer(const IBuffer&) = delete;
//    IBuffer& operator=(const IBuffer&) = delete;
//    IBuffer(IBuffer&&) = delete;
//    IBuffer& operator=(IBuffer&&) = delete;
//
//protected:
//    IBuffer() = default;
//};

//////////////////////////////////////////////////////////////////////////
// Shader
//////////////////////////////////////////////////////////////////////////

// Shader type mask. The values match ones used in Vulkan.
//enum class ShaderType : uint16_t
//{
//    None = 0x0000,
//
//    Compute = 0x0020,
//
//    Vertex = 0x0001,
//    Hull = 0x0002,
//    Domain = 0x0004,
//    Geometry = 0x0008,
//    Pixel = 0x0010,
//    Amplification = 0x0040,
//    Mesh = 0x0080,
//    AllGraphics = 0x00DF,
//
//    RayGeneration = 0x0100,
//    AnyHit = 0x0200,
//    ClosestHit = 0x0400,
//    Miss = 0x0800,
//    Intersection = 0x1000,
//    Callable = 0x2000,
//    AllRayTracing = 0x3F00,
//
//    All = 0x3FFF,
//};
//
//enum class FastGeometryShaderFlags : uint8_t
//{
//    ForceFastGS = 0x01,
//    UseViewportMask = 0x02,
//    OffsetTargetIndexByViewportIndex = 0x04,
//    StrictApiOrder = 0x08
//};
//
//struct ShaderDesc
//{
//    ShaderType ShaderType = ShaderType::None;
//    std::string DebugName;
//    std::string EntryName = "main";
//};
//
//class IShader
//{
//public:
//    virtual ~IShader() = default;
//    IShader(const IShader&) = delete;
//    IShader& operator=(const IShader&) = delete;
//    IShader(IShader&&) = delete;
//    IShader& operator=(IShader&&) = delete;
//
//protected:
//    IShader() = default;
//};

//////////////////////////////////////////////////////////////////////////
// Device
//////////////////////////////////////////////////////////////////////////

class IDevice
{
public:
    virtual ~IDevice() = default;
    IDevice(const IDevice&) = delete;
    IDevice& operator=(const IDevice&) = delete;
    IDevice(IDevice&&) = delete;
    IDevice& operator=(IDevice&&) = delete;

    // Set properties
    //virtual void SetClearColor(const Color& color) = 0;
    //virtual void SetVSync(bool enabled) = 0;

    // Resource creation
    //[[nodiscard]] virtual std::unique_ptr<IInputLayout> CreateInputLayout(const VertexLayout& layout) = 0;
    //[[nodiscard]] virtual std::unique_ptr<IBuffer> CreateBuffer(const BufferDesc& desc, const void* data) = 0;
    //[[nodiscard]] virtual std::unique_ptr<IShader> CreateShader(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource) = 0;

    // Resource set
    //virtual void SetInputLayout(const IInputLayout& inputLayout) = 0;
    //virtual void SetVertexBuffer(const IBuffer& buffer) = 0;
    //virtual void SetIndexBuffer(const IBuffer& buffer) = 0;
    //virtual void SetShader(const IShader& shader) = 0;

    // Drawing
    //virtual void BeginFrame() = 0;
    //virtual void EndFrame() = 0;
    //virtual void Draw(uint32_t count) = 0;
    //virtual void DrawIndexed(uint32_t count) = 0;

protected:
    IDevice() = default;
};

}

//////////////////////////////////////////////////////////////////////////
// Command List
//////////////////////////////////////////////////////////////////////////

class ICommandList
{
public:
    virtual ~ICommandList() = default;
    ICommandList(const ICommandList&) = delete;
    ICommandList& operator=(const ICommandList&) = delete;
    ICommandList(ICommandList&&) = delete;
    ICommandList& operator=(ICommandList&&) = delete;

protected:
    ICommandList() = default;
};


//template <>
//inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::rhi::FormatSupport> = true;
//
//template <>
//inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::rhi::ShaderType> = true;
//
//template <>
//inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::rhi::FastGeometryShaderFlags> = true;
