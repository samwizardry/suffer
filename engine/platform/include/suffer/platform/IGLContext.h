#pragma once

namespace suffer::platform {

using GLProc = void (*)();
using GLLoadFunc = GLProc(*)(const char*);

class IGLContext {
public:
    virtual ~IGLContext() = default;
    IGLContext(const IGLContext&) = delete;
    IGLContext& operator=(const IGLContext&) = delete;
    IGLContext(IGLContext&&) = delete;
    IGLContext& operator=(IGLContext&&) = delete;

    [[nodiscard]] virtual GLLoadFunc GetProcAddressLoader() const noexcept = 0;
    virtual void SwapBuffers() = 0;
    virtual void SetVSync(bool enabled) = 0;

protected:
    IGLContext() = default;
};

}
