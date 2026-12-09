// decl
#include "GLInputLayout.h"

// std
#include <memory>

// deps
#include <glad/gl.h>
#include <suffer/rhi/RHI.h>

namespace {

GLenum ToGLFormat(suffer::rhi::Format format)
{
    switch (format)
    {
    case suffer::rhi::Format::RGB32_FLOAT:
    case suffer::rhi::Format::RGBA32_FLOAT: return GL_FLOAT;
    default: return 0;
    }
}

GLint ToGLSize(suffer::rhi::Format format)
{
    switch (format)
    {
    case suffer::rhi::Format::RGB32_FLOAT: return 3;
    case suffer::rhi::Format::RGBA32_FLOAT: return 4;
    default: return 0;
    }
}

GLuint GetFormatSize(suffer::rhi::Format format)
{
    switch (format)
    {
    case suffer::rhi::Format::RGB32_FLOAT: return 12;
    case suffer::rhi::Format::RGBA32_FLOAT: return 16;
    default: return 0;
    }
}

}

namespace suffer::rhi::opengl {

std::unique_ptr<GLInputLayout> GLInputLayout::Create(const VertexLayout& layout)
{
    auto inputLayout = std::unique_ptr<GLInputLayout>{ new GLInputLayout{} };
    if (!inputLayout->Init(layout))
    {
        return nullptr;
    }

    return inputLayout;
}

bool GLInputLayout::Init(const VertexLayout& layout)
{
    glCreateVertexArrays(1, &m_Native);

    GLuint offset{ 0 };

    for (const auto& elem : layout.Elements)
    {
        glEnableVertexArrayAttrib(m_Native, elem.SemanticIndex);
        glVertexArrayAttribFormat(m_Native, elem.SemanticIndex, ToGLSize(elem.Format), ToGLFormat(elem.Format), GL_FALSE, offset);
        glVertexArrayAttribBinding(m_Native, elem.SemanticIndex, 0);

        offset += GetFormatSize(elem.Format);
    }

    return true;
}

GLInputLayout::~GLInputLayout()
{
    if (m_Native != 0)
    {
        glDeleteVertexArrays(1, &m_Native);
    }
}

}
