#pragma once

// c++ std
#include <memory>
#include <cstdint>
#include <string_view>

// third party
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::opengl {

class GLShader final : public IShader
{
public:
    [[nodiscard]] static std::unique_ptr<GLShader> Create(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource);

    ~GLShader() override;

    GLShader(const GLShader&) = delete;
    GLShader& operator=(const GLShader&) = delete;
    GLShader(GLShader&&) = delete;
    GLShader& operator=(GLShader&&) = delete;

    [[nodiscard]] uint32_t GetNative() const noexcept { return m_Native; }

private:
    GLShader() = default;
    [[nodiscard]] bool Init(const ShaderDesc& desc, std::string_view vsSource, std::string_view psSource);

    uint32_t m_Native = 0;
};

}
