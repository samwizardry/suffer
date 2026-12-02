// declaration
#include "GLGraphicsDevice.h"

// third party
#include <glad/gl.h>
#include <suffer/core/Log.h>

// current target
#include "suffer/rhi/opengl/GLGraphicsDevice.h"

namespace suffer::rhi::opengl {

std::unique_ptr<GLGraphicsDevice> GLGraphicsDevice::Create(const suffer::platform::IWindow& window)
{
    platform::IGLContext* context = window.GetGLContext();
    if (!context)
    {
        suffer::core::Log::Info("IGLContext was null.");
        return nullptr;
    }

    auto graphicsDevice = std::unique_ptr<GLGraphicsDevice>{ new GLGraphicsDevice{ *context } };
    if (!graphicsDevice->Init())
    {
        return nullptr;
    }

    return graphicsDevice;
}

bool GLGraphicsDevice::Init()
{
    if (!gladLoadGL(m_Context.GetProcAddressLoader()))
    {
        suffer::core::Log::Info("gladLoadGL failed.");
        return false;
    }

    return true;
}

GLGraphicsDevice::GLGraphicsDevice(platform::IGLContext& context)
    : m_Context{ context }
{
}

GLGraphicsDevice::~GLGraphicsDevice()
{
}

void GLGraphicsDevice::SetClearColor(const suffer::rhi::Color& color)
{
    glClearColor(color.r, color.g, color.b, color.a);
}

void GLGraphicsDevice::SetVSync(bool enabled)
{
    m_Context.SetVSync(enabled);
}

void GLGraphicsDevice::BeginFrame()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void GLGraphicsDevice::EndFrame()
{
    m_Context.SwapBuffers();
}

std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(const suffer::platform::IWindow& window)
{
    return GLGraphicsDevice::Create(window);
}

}
