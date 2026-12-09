// decl
#include "GLGraphicsDevice.h"

// std
#include <memory>
#include <cstdint>

// deps
#include <glad/gl.h>
#include <suffer/core/Log.h>
#include <suffer/platform/IGLContext.h>
#include <suffer/rhi/RHI.h>

// target
#include "suffer/rhi/opengl/OpenGL.h"
#include "Constants.h"
#include "GLInputLayout.h"
#include "GLBuffer.h"
#include "GLShader.h"

namespace suffer::rhi::opengl {

std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(suffer::platform::IGLContext* context)
{
    return GLGraphicsDevice::Create(context);
}

std::unique_ptr<GLGraphicsDevice> GLGraphicsDevice::Create(suffer::platform::IGLContext* context)
{
    if (!context)
    {
        SUFFER_LOG_ERROR(OGLLogCategory, "IGLContext was null.");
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
        SUFFER_LOG_ERROR(OGLLogCategory, "gladLoadGL failed.");
        return false;
    }

    return true;
}

GLGraphicsDevice::GLGraphicsDevice(suffer::platform::IGLContext& context)
    : m_Context{ context }
{
}

// Set properties
void GLGraphicsDevice::SetClearColor(const suffer::rhi::Color& color)
{
    glClearColor(color.R, color.G, color.B, color.A);
}

void GLGraphicsDevice::SetVSync(bool enabled)
{
    m_Context.SetVSync(enabled);
}

// Resource creation
std::unique_ptr<IInputLayout> GLGraphicsDevice::CreateInputLayout(const VertexLayout& layout)
{
    return GLInputLayout::Create(layout);
}

std::unique_ptr<IBuffer> GLGraphicsDevice::CreateBuffer(const BufferDesc& desc, const void* data)
{
    return GLBuffer::Create(desc, data);
}

std::unique_ptr<IShader> GLGraphicsDevice::CreateShader(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource)
{
    return GLShader::Create(desc, vsSource, psSource);
}

// Resource set
void GLGraphicsDevice::SetInputLayout(const IInputLayout& inputLayout)
{
    const auto& glInputLayout = dynamic_cast<const GLInputLayout&>(inputLayout);
    m_BoundVAO = glInputLayout.GetNative();
    glBindVertexArray(m_BoundVAO);
}

void GLGraphicsDevice::SetVertexBuffer(const IBuffer& buffer)
{
    const auto& glBuffer = dynamic_cast<const GLBuffer&>(buffer);
    glVertexArrayVertexBuffer(m_BoundVAO, 0, glBuffer.GetNative(), 0, 28);
}

void GLGraphicsDevice::SetIndexBuffer(const IBuffer& buffer)
{
    const auto& glBuffer = dynamic_cast<const GLBuffer&>(buffer);
    glVertexArrayElementBuffer(m_BoundVAO, glBuffer.GetNative());
}

void GLGraphicsDevice::SetShader(const IShader& shader)
{
    const auto& glShader = dynamic_cast<const GLShader&>(shader);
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

void GLGraphicsDevice::DrawIndexed(uint32_t count)
{
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(count), GL_UNSIGNED_INT, nullptr);
}

}
