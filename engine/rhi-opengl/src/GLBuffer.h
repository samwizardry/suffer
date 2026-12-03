#pragma once

// std
#include <memory>
#include <cstdint>

// third party
#include <suffer/rhi/RHI.h>
#include <suffer/rhi/IBuffer.h>

namespace suffer::rhi::opengl {

class GLBuffer final : public IBuffer
{
public:
    [[nodiscard]] static std::unique_ptr<GLBuffer> Create(const BufferDesc& desc, const void* data);

    ~GLBuffer() override;

    GLBuffer(const GLBuffer&) = delete;
    GLBuffer& operator=(const GLBuffer&) = delete;
    GLBuffer(GLBuffer&&) = delete;
    GLBuffer& operator=(GLBuffer&&) = delete;

    [[nodiscard]] uint32_t GetNative() const noexcept { return m_Native; }

private:
    GLBuffer();
    [[nodiscard]] bool Init(const BufferDesc& desc, const void* data);

private:
    uint32_t m_Native = 0;
};

}
