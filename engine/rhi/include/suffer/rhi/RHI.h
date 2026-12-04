#pragma once

// c++ std
#include <cstdint>
#include <cmath>
#include <string>
#include <string_view>
#include <memory>

// core
#include <suffer/core/Core.h>

// third party
#include <suffer/core/Log.h>

namespace suffer::rhi {

inline constexpr suffer::core::LogCategory RHILogCategory{ "RHI" };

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
    float r, g, b, a;

    Color() : r(0.f), g(0.f), b(0.f), a(0.f) {}
    Color(float c) : r(c), g(c), b(c), a(c) {}
    Color(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}

    bool operator ==(const Color& _b) const { return r == _b.r && g == _b.g && b == _b.b && a == _b.a; }
    bool operator !=(const Color& _b) const { return !(*this == _b); }
};

struct Viewport
{
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;

    Viewport() : minX(0.f), maxX(0.f), minY(0.f), maxY(0.f), minZ(0.f), maxZ(1.f) {}

    Viewport(float width, float height) : minX(0.f), maxX(width), minY(0.f), maxY(height), minZ(0.f), maxZ(1.f) {}

    Viewport(float _minX, float _maxX, float _minY, float _maxY, float _minZ, float _maxZ)
        : minX(_minX), maxX(_maxX), minY(_minY), maxY(_maxY), minZ(_minZ), maxZ(_maxZ)
    {
    }

    bool operator ==(const Viewport& b) const
    {
        return minX == b.minX
            && minY == b.minY
            && minZ == b.minZ
            && maxX == b.maxX
            && maxY == b.maxY
            && maxZ == b.maxZ;
    }
    bool operator !=(const Viewport& b) const { return !(*this == b); }

    [[nodiscard]] float width() const { return maxX - minX; }
    [[nodiscard]] float height() const { return maxY - minY; }
};

struct Rect
{
    int minX, maxX;
    int minY, maxY;

    Rect() : minX(0), maxX(0), minY(0), maxY(0) {}
    Rect(int width, int height) : minX(0), maxX(width), minY(0), maxY(height) {}
    Rect(int _minX, int _maxX, int _minY, int _maxY) : minX(_minX), maxX(_maxX), minY(_minY), maxY(_maxY) {}
    explicit Rect(const Viewport& viewport)
        : minX(int(floorf(viewport.minX)))
        , maxX(int(ceilf(viewport.maxX)))
        , minY(int(floorf(viewport.minY)))
        , maxY(int(ceilf(viewport.maxY)))
    {
    }

    bool operator ==(const Rect& b) const {
        return minX == b.minX && minY == b.minY && maxX == b.maxX && maxY == b.maxY;
    }
    bool operator !=(const Rect& b) const { return !(*this == b); }

    [[nodiscard]] int width() const { return maxX - minX; }
    [[nodiscard]] int height() const { return maxY - minY; }
};

enum class GraphicsAPI : uint8_t
{
    OpenGL = 1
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

const FormatInfo& getFormatInfo(Format format);

enum class FormatSupport : uint32_t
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

ENUM_CLASS_FLAG_OPERATORS(FormatSupport)

//////////////////////////////////////////////////////////////////////////
// Input layout
//////////////////////////////////////////////////////////////////////////

class IInputLayout
{
public:
    virtual ~IInputLayout() = default;
    IInputLayout(const IInputLayout&) = delete;
    IInputLayout& operator=(const IInputLayout&) = delete;
    IInputLayout(IInputLayout&&) = delete;
    IInputLayout& operator=(IInputLayout&&) = delete;

protected:
    IInputLayout() = default;
};

//////////////////////////////////////////////////////////////////////////
// Buffer
//////////////////////////////////////////////////////////////////////////

struct BufferDesc
{
    uint64_t ByteSize = 0;
    uint32_t StructStride = 0; // if non-zero it's structured
};

class IBuffer
{
public:
    virtual ~IBuffer() = default;
    IBuffer(const IBuffer&) = delete;
    IBuffer& operator=(const IBuffer&) = delete;
    IBuffer(IBuffer&&) = delete;
    IBuffer& operator=(IBuffer&&) = delete;

protected:
    IBuffer() = default;
};

//////////////////////////////////////////////////////////////////////////
// Shader
//////////////////////////////////////////////////////////////////////////

// Shader type mask. The values match ones used in Vulkan.
enum class ShaderType : uint16_t
{
    None = 0x0000,

    Compute = 0x0020,

    Vertex = 0x0001,
    Hull = 0x0002,
    Domain = 0x0004,
    Geometry = 0x0008,
    Pixel = 0x0010,
    Amplification = 0x0040,
    Mesh = 0x0080,
    AllGraphics = 0x00DF,

    RayGeneration = 0x0100,
    AnyHit = 0x0200,
    ClosestHit = 0x0400,
    Miss = 0x0800,
    Intersection = 0x1000,
    Callable = 0x2000,
    AllRayTracing = 0x3F00,

    All = 0x3FFF,
};

ENUM_CLASS_FLAG_OPERATORS(ShaderType)

enum class FastGeometryShaderFlags : uint8_t
{
    ForceFastGS = 0x01,
    UseViewportMask = 0x02,
    OffsetTargetIndexByViewportIndex = 0x04,
    StrictApiOrder = 0x08
};

ENUM_CLASS_FLAG_OPERATORS(FastGeometryShaderFlags)

struct CustomSemantic
{
    enum Type
    {
        Undefined = 0,
        XRight = 1,
        ViewportMask = 2
    };

    Type type;
    std::string name;

    constexpr CustomSemantic& setType(Type value) { type = value; return *this; }
    CustomSemantic& setName(const std::string& value) { name = value; return *this; }
};

struct ShaderDesc
{
    ShaderType shaderType = ShaderType::None;
    std::string debugName;
    std::string entryName = "main";

    int hlslExtensionsUAV = -1;

    bool useSpecificShaderExt = false;
    uint32_t numCustomSemantics = 0;
    CustomSemantic* pCustomSemantics = nullptr;

    FastGeometryShaderFlags fastGSFlags = FastGeometryShaderFlags(0);
    uint32_t* pCoordinateSwizzling = nullptr;

    constexpr ShaderDesc& setShaderType(ShaderType value) { shaderType = value; return *this; }
    ShaderDesc& setDebugName(const std::string& value) { debugName = value; return *this; }
    ShaderDesc& setEntryName(const std::string& value) { entryName = value; return *this; }
    constexpr ShaderDesc& setHlslExtensionsUAV(int value) { hlslExtensionsUAV = value; return *this; }
    constexpr ShaderDesc& setUseSpecificShaderExt(bool value) { useSpecificShaderExt = value; return *this; }
    constexpr ShaderDesc& setCustomSemantics(uint32_t count, CustomSemantic* data) {
        numCustomSemantics = count;
        pCustomSemantics = data; return *this;
    }
    constexpr ShaderDesc& setFastGSFlags(FastGeometryShaderFlags value) { fastGSFlags = value; return *this; }
    constexpr ShaderDesc& setCoordinateSwizzling(uint32_t* value) { pCoordinateSwizzling = value; return *this; }
};

struct ShaderSpecialization
{
    uint32_t constantID = 0;
    union
    {
        uint32_t u = 0;
        int32_t i;
        float f;
    } value;

    static ShaderSpecialization UInt32(uint32_t constantID, uint32_t u)
    {
        ShaderSpecialization s;
        s.constantID = constantID;
        s.value.u = u;
        return s;
    }

    static ShaderSpecialization Int32(uint32_t constantID, int32_t i)
    {
        ShaderSpecialization s;
        s.constantID = constantID;
        s.value.i = i;
        return s;
    }

    static ShaderSpecialization Float(uint32_t constantID, float f)
    {
        ShaderSpecialization s;
        s.constantID = constantID;
        s.value.f = f;
        return s;
    }
};

class IShader
{
public:
    virtual ~IShader() = default;
    IShader(const IShader&) = delete;
    IShader& operator=(const IShader&) = delete;
    IShader(IShader&&) = delete;
    IShader& operator=(IShader&&) = delete;

protected:
    IShader() = default;
};

//////////////////////////////////////////////////////////////////////////
// Graphics Device
//////////////////////////////////////////////////////////////////////////

class IGraphicsDevice
{
public:
    virtual ~IGraphicsDevice() = default;
    IGraphicsDevice(const IGraphicsDevice&) = delete;
    IGraphicsDevice& operator=(const IGraphicsDevice&) = delete;
    IGraphicsDevice(IGraphicsDevice&&) = delete;
    IGraphicsDevice& operator=(IGraphicsDevice&&) = delete;

    // Set properties
    virtual void SetClearColor(const Color& color) = 0;
    virtual void SetVSync(bool enabled) = 0;

    // Resource creation
    [[nodiscard]] virtual std::unique_ptr<IInputLayout> CreateInputLayout() = 0;
    [[nodiscard]] virtual std::unique_ptr<IBuffer> CreateBuffer(const BufferDesc& desc, const void* data) = 0;
    [[nodiscard]] virtual std::unique_ptr<IShader> CreateShader(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource) = 0;

    // Resource set
    virtual void SetInputLayout(const IInputLayout& inputLayout) = 0;
    virtual void SetVertexBuffer(const IBuffer& buffer) = 0;
    virtual void SetIndexBuffer(const IBuffer& buffer) = 0;
    virtual void SetShader(const IShader& shader) = 0;

    // Drawing
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void Draw(uint32_t count) = 0;
    virtual void DrawIndexed(uint32_t count) = 0;

protected:
    IGraphicsDevice() = default;
};

}
