#pragma once

// std
#include <memory>
#include <cstdint>

// third party
#include <suffer/rhi/IInputLayout.h>

namespace suffer::rhi::opengl {


class GLInputLayout final : public IInputLayout
{
public:
    [[nodiscard]] static std::unique_ptr<GLInputLayout> Create();

    ~GLInputLayout() override;

    GLInputLayout(const GLInputLayout&) = delete;
    GLInputLayout& operator=(const GLInputLayout&) = delete;
    GLInputLayout(GLInputLayout&&) = delete;
    GLInputLayout& operator=(GLInputLayout&&) = delete;

    [[nodiscard]] uint32_t GetNative() const noexcept { return m_Native; }

private:
    GLInputLayout();
    [[nodiscard]] bool Init();

private:
    uint32_t m_Native = 0;
};

}
