#pragma once

// std
#include <memory>

// current target
#include "suffer/platform/IWindow.h"

namespace suffer::platform {

class IPlatform {
public:
    virtual ~IPlatform() = default;
    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    virtual void PollEvents() = 0;
    [[nodiscard]] virtual bool ShouldClose() const noexcept = 0;
    [[nodiscard]] virtual std::unique_ptr<IWindow> CreateWindow(const WindowDesc& desc) = 0;

protected:
    IPlatform() = default;
};

[[nodiscard]] std::unique_ptr<IPlatform> CreatePlatform();

}
