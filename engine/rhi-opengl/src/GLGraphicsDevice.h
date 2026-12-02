#pragma once

// std
#include <memory>

// third party
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IGLContext.h>
#include <suffer/rhi/IGraphicsDevice.h>

namespace suffer::rhi::opengl {

class GLGraphicsDevice final : public IGraphicsDevice
{
public:
    [[nodiscard]] static std::unique_ptr<GLGraphicsDevice> Create(const suffer::platform::IWindow& window);

    ~GLGraphicsDevice() override;

    GLGraphicsDevice(const GLGraphicsDevice&) = delete;
    GLGraphicsDevice& operator=(const GLGraphicsDevice&) = delete;
    GLGraphicsDevice(GLGraphicsDevice&&) = delete;
    GLGraphicsDevice& operator=(GLGraphicsDevice&&) = delete;

    void SetClearColor(const rhi::Color& color) override;
    void SetVSync(bool enabled) override;

    void BeginFrame() override;
    void EndFrame() override;

private:
    explicit GLGraphicsDevice(platform::IGLContext& context);

    [[nodiscard]] bool Init();

private:
    platform::IGLContext& m_Context;
};

}
