#pragma once

// current target
#include "suffer/platform/IPlatform.h"

namespace suffer::platform {

class SDLPlatform final : public IPlatform {
public:
    [[nodiscard]] static std::unique_ptr<SDLPlatform> Create();

    ~SDLPlatform() override;

    SDLPlatform(const SDLPlatform&) = delete;
    SDLPlatform& operator=(const SDLPlatform&) = delete;
    SDLPlatform(SDLPlatform&&) = delete;
    SDLPlatform& operator=(SDLPlatform&&) = delete;

    void PollEvents() override;
    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

    [[nodiscard]] std::unique_ptr<IWindow> CreateWindow(const WindowDesc& desc) override;

private:
    SDLPlatform();

    [[nodiscard]] bool Init();

private:
    bool m_VideoInitialized = false;
    bool m_ShouldClose = false;
};

}
