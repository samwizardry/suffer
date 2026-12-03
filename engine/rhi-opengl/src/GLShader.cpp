// declaration
#include "GLShader.h"

// third party
#include <glad/gl.h>
#include <suffer/core/Log.h>

namespace suffer::rhi::opengl {

std::unique_ptr<GLShader> GLShader::Create(const ShaderDesc& desc, const char* vsSource, const char* psSource)
{
    auto shader = std::unique_ptr<GLShader>{ new GLShader{} };
    if (!shader->Init(desc, vsSource, psSource))
    {
        return nullptr;
    }

    return shader;
}

bool GLShader::Init(const ShaderDesc& desc, const char* vsSource, const char* psSource)
{
    unsigned int vs;
    vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vsSource, NULL);
    glCompileShader(vs);

    int success;
    char infoLog[512];

    glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vs, 512, NULL, infoLog);
        core::Log::Info("Vertex shader compilation failed: " + std::string{ infoLog });

        glDeleteShader(vs);
        return false;
    }

    unsigned int ps;
    ps = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(ps, 1, &psSource, NULL);
    glCompileShader(ps);

    glGetShaderiv(ps, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(ps, 512, NULL, infoLog);
        core::Log::Info("Pixel shader compilation failed: " + std::string{ infoLog });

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
        core::Log::Info("Shader program link failed: " + std::string{ infoLog });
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
