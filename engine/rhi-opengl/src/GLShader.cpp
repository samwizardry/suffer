// declaration
#include "GLShader.h"

// third party
#include <glad/gl.h>
#include <suffer/core/Log.h>

// current target
#include "suffer/rhi/opengl/OpenGL.h"
#include "Constants.h"

namespace suffer::rhi::opengl {

std::unique_ptr<GLShader> GLShader::Create(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource)
{
    auto shader = std::unique_ptr<GLShader>{ new GLShader{} };
    if (!shader->Init(desc, vsSource, psSource))
    {
        return nullptr;
    }

    return shader;
}

bool GLShader::Init(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource)
{
    std::uint32_t vs = glCreateShader(GL_VERTEX_SHADER);
    const char* vsPtr = vsSource.data();
    const GLint vsLen = static_cast<GLint>(vsSource.size());
    glShaderSource(vs, 1, &vsPtr, &vsLen);
    glCompileShader(vs);

    int success;
    char infoLog[512];

    glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vs, 512, NULL, infoLog);
        SUFFER_LOG_ERROR(OGLLogCategory, "Vertex shader compilation failed: {}", infoLog);

        glDeleteShader(vs);
        return false;
    }

    std::uint32_t ps = glCreateShader(GL_FRAGMENT_SHADER);
    const char* psPtr = psSource.data();
    const GLint psLen = static_cast<GLint>(psSource.size());
    glShaderSource(ps, 1, &psPtr, &psLen);
    glCompileShader(ps);

    glGetShaderiv(ps, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(ps, 512, NULL, infoLog);
        SUFFER_LOG_ERROR(OGLLogCategory, "Pixel shader compilation failed: {}", infoLog);

        glDeleteShader(ps);
        glDeleteShader(vs);
        return false;
    }

    m_Native = glCreateProgram();
    glAttachShader(m_Native, vs);
    glAttachShader(m_Native, ps);
    glLinkProgram(m_Native);

    glDeleteShader(vs);
    glDeleteShader(ps);

    glGetProgramiv(m_Native, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_Native, 512, nullptr, infoLog);
        SUFFER_LOG_ERROR(OGLLogCategory, "Shader program link failed: {}", infoLog);
        return false;
    }

    return true;
}

GLShader::GLShader()
{
}

GLShader::~GLShader()
{
    if (m_Native != 0)
    {
        glDeleteProgram(m_Native);
    }
}

}
