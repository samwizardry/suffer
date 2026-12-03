// declaration
#include "GLInputLayout.h"

// third party
#include <glad/gl.h>

namespace suffer::rhi::opengl {

std::unique_ptr<GLInputLayout> GLInputLayout::Create()
{
    auto inputLayout = std::unique_ptr<GLInputLayout>{ new GLInputLayout{} };
    if (!inputLayout->Init())
    {
        return nullptr;
    }

    return inputLayout;
}

bool GLInputLayout::Init()
{
    glCreateVertexArrays(1, &m_Native);
    glEnableVertexArrayAttrib(m_Native, 0);
    glVertexArrayAttribFormat(m_Native, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m_Native, 0, 0);
    return true;
}

GLInputLayout::GLInputLayout()
{
}

GLInputLayout::~GLInputLayout()
{
    if (m_Native != 0)
    {
        glDeleteVertexArrays(1, &m_Native);
    }
}

}
