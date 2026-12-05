// decl
#include "GLBuffer.h"

// std
#include <memory>

// deps
#include <glad/gl.h>
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::opengl {

std::unique_ptr<GLBuffer> GLBuffer::Create(const BufferDesc& desc, const void* data)
{
    auto buffer = std::unique_ptr<GLBuffer>{ new GLBuffer{} };
    if (!buffer->Init(desc, data))
    {
        return nullptr;
    }

    return buffer;
}

bool GLBuffer::Init(const BufferDesc& desc, const void* data)
{
    glCreateBuffers(1, &m_Native);
    glNamedBufferData(m_Native, static_cast<GLsizeiptr>(desc.ByteSize), data, GL_STATIC_DRAW);

    return true;
}

GLBuffer::~GLBuffer()
{
    if (m_Native != 0)
    {
        glDeleteBuffers(1, &m_Native);
    }
}

}
