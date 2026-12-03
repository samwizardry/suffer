#pragma once

// std
#include <memory>
#include <cstdint>

// third party
#include <suffer/rhi/IShader.h>

namespace suffer::rhi::opengl {

class GLShader final : public IShader
{
public:
    [[nodiscard]] static std::unique_ptr<GLShader> Create(const ShaderDesc& desc, const char* vsSource, const char* psSource);

    ~GLShader() override;

    GLShader(const GLShader&) = delete;
    GLShader& operator=(const GLShader&) = delete;
    GLShader(GLShader&&) = delete;
    GLShader& operator=(GLShader&&) = delete;

    [[nodiscard]] uint32_t GetNative() const { return m_Native; }

private:
    GLShader();
    [[nodiscard]] bool Init(const ShaderDesc& desc, const char* vsSource, const char* psSource);

private:
    uint32_t m_Native = 0;
};

}
