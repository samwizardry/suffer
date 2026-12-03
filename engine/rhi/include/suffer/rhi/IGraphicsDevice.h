#pragma once

// std
#include <memory>
#include <string_view>

// current target
#include "RHI.h"
#include "IInputLayout.h"
#include "IBuffer.h"
#include "IShader.h"

namespace suffer::rhi {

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

protected:
    IGraphicsDevice() = default;
};

}
