#pragma once

// std
#include <memory>
#include <cstdint>

// deps
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::opengl {


class GLInputLayout final : public IInputLayout
{
public:
    [[nodiscard]] static std::unique_ptr<GLInputLayout> Create(const VertexLayout& layout);

    ~GLInputLayout() override;

    GLInputLayout(const GLInputLayout&) = delete;
    GLInputLayout& operator=(const GLInputLayout&) = delete;
    GLInputLayout(GLInputLayout&&) = delete;
    GLInputLayout& operator=(GLInputLayout&&) = delete;

    [[nodiscard]] uint32_t GetNative() const noexcept { return m_Native; }

private:
    GLInputLayout() = default;
    [[nodiscard]] bool Init(const VertexLayout& layout);

    uint32_t m_Native = 0;
};

}
