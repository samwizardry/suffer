#pragma once

// std
#include <memory>
#include <cstdint>
#include <string_view>

// deps
#include <suffer/platform/IGLContext.h>
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::opengl {

class GLGraphicsDevice final : public IGraphicsDevice
{
public:
    [[nodiscard]] static std::unique_ptr<GLGraphicsDevice> Create(suffer::platform::IGLContext* context);

    ~GLGraphicsDevice() override = default;

    GLGraphicsDevice(const GLGraphicsDevice&) = delete;
    GLGraphicsDevice& operator=(const GLGraphicsDevice&) = delete;
    GLGraphicsDevice(GLGraphicsDevice&&) = delete;
    GLGraphicsDevice& operator=(GLGraphicsDevice&&) = delete;

    // Set properties
    void SetClearColor(const Color& color) override;
    void SetVSync(bool enabled) override;

    // Resource creation
    [[nodiscard]] std::unique_ptr<IInputLayout> CreateInputLayout(const VertexLayout& layout) override;
    [[nodiscard]] std::unique_ptr<IBuffer> CreateBuffer(const BufferDesc& desc, const void* data) override;
    [[nodiscard]] std::unique_ptr<IShader> CreateShader(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource) override;

    // Resource set
    void SetInputLayout(const IInputLayout& inputLayout) override;
    void SetVertexBuffer(const IBuffer& buffer) override;
    void SetIndexBuffer(const IBuffer& buffer) override;
    void SetShader(const IShader& shader) override;

    // Drawing
    void BeginFrame() override;
    void EndFrame() override;
    void Draw(uint32_t count) override;
    void DrawIndexed(uint32_t count) override;

private:
    explicit GLGraphicsDevice(suffer::platform::IGLContext& context);
    [[nodiscard]] bool Init();

    suffer::platform::IGLContext& m_Context;
    uint32_t m_BoundVAO = 0;
};

}
