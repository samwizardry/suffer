// decl
#include "GLShader.h"

// std
#include <cstdint>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

// deps
#include <glad/gl.h>
#include <suffer/core/Log.h>
#include <suffer/rhi/RHI.h>

// target
#include "Constants.h"

namespace {

std::string GetShaderInfoLog(uint32_t shader)
{
    int len{};
    glGetShaderiv(shader, GL_COMPILE_STATUS, &len);

    if (len <= 1)
    {
        return {};
    }

    std::string log(static_cast<size_t>(len), '\0');
    glGetShaderInfoLog(shader, len, nullptr, log.data());
    return log;
}

std::string GetProgramInfoLog(uint32_t program)
{
    int len{};
    glGetProgramiv(program, GL_LINK_STATUS, &len);

    if (len <= 1)
    {
        return {};
    }

    std::string log(static_cast<size_t>(len), '\0');
    glGetProgramInfoLog(program, len, nullptr, log.data());
    return log;
}

}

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
    const uint32_t vs = glCreateShader(GL_VERTEX_SHADER);
    const char* vsPtr = vsSource.data();
    const auto vsLen = static_cast<GLint>(vsSource.size());
    glShaderSource(vs, 1, &vsPtr, &vsLen);
    glCompileShader(vs);

    std::string infoLog = GetShaderInfoLog(vs);
    if (!infoLog.empty())
    {
        SUFFER_LOG_ERROR(OGLLogCategory, "Vertex shader compilation failed: {}", infoLog);
        glDeleteShader(vs);
        return false;
    }

    const uint32_t ps = glCreateShader(GL_FRAGMENT_SHADER);
    const char* psPtr = psSource.data();
    const auto psLen = static_cast<GLint>(psSource.size());
    glShaderSource(ps, 1, &psPtr, &psLen);
    glCompileShader(ps);

    infoLog = GetShaderInfoLog(ps);
    if (!infoLog.empty())
    {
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

    infoLog = GetProgramInfoLog(m_Native);
    if (!infoLog.empty())
    {
        SUFFER_LOG_ERROR(OGLLogCategory, "Shader program link failed: {}", infoLog);
        return false;
    }

    return true;
}

GLShader::~GLShader()
{
    if (m_Native != 0)
    {
        glDeleteProgram(m_Native);
    }
}

}
