// declaration
#include "GLGraphicsDevice.h"

// third party
#include <glad/gl.h>
#include <suffer/core/Log.h>

// current target
#include "suffer/rhi/opengl/OpenGLBackend.h"
#include "GLInputLayout.h"
#include "GLBuffer.h"
#include "GLShader.h"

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

// Set properties
void GLGraphicsDevice::SetClearColor(const suffer::rhi::Color& color)
{
    glClearColor(color.r, color.g, color.b, color.a);
}

void GLGraphicsDevice::SetVSync(bool enabled)
{
    m_Context.SetVSync(enabled);
}

// Resource creation
std::unique_ptr<IInputLayout> GLGraphicsDevice::CreateInputLayout()
{
    return GLInputLayout::Create();
}

std::unique_ptr<IBuffer> GLGraphicsDevice::CreateBuffer(const BufferDesc& desc, const void* data)
{
    return GLBuffer::Create(desc, data);
}

std::unique_ptr<IShader> GLGraphicsDevice::CreateShader(const ShaderDesc& desc, const char* vsSource, const char* psSource)
{
    return GLShader::Create(desc, vsSource, psSource);
}

// Resource set
void GLGraphicsDevice::SetInputLayout(const IInputLayout& inputLayout)
{
    const GLInputLayout& glInputLayout = static_cast<const GLInputLayout&>(inputLayout);
    m_BoundVAO = glInputLayout.GetNative();
    glBindVertexArray(m_BoundVAO);
}

void GLGraphicsDevice::SetVertexBuffer(const IBuffer& buffer)
{
    const GLBuffer& glBuffer = static_cast<const GLBuffer&>(buffer);
    glVertexArrayVertexBuffer(m_BoundVAO, 0, glBuffer.GetNative(), 0, 12);
}

void GLGraphicsDevice::SetIndexBuffer(const IBuffer& buffer)
{
    const GLBuffer& glBuffer = static_cast<const GLBuffer&>(buffer);
    glVertexArrayElementBuffer(m_BoundVAO, glBuffer.GetNative());
}

void GLGraphicsDevice::SetShader(const IShader& shader)
{
    const GLShader& glShader = static_cast<const GLShader&>(shader);
    glUseProgram(glShader.GetNative());
}

// Drawing
void GLGraphicsDevice::BeginFrame()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void GLGraphicsDevice::EndFrame()
{
    m_Context.SwapBuffers();
}

void GLGraphicsDevice::Draw(uint32_t count)
{
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
}

std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(const suffer::platform::IWindow& window)
{
    return GLGraphicsDevice::Create(window);
}

}
