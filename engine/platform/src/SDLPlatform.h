#pragma once

// target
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

    [[nodiscard]] std::unique_ptr<IWindow> CreateWindow(const WindowDesc& desc) override;

    void PollEvents() override;
    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

    [[nodiscard]] const KeyboardState& GetKeyboard() const noexcept override { return m_Keyboard; }

private:
    SDLPlatform() = default;
    [[nodiscard]] bool Init();

private:
    bool m_VideoInitialized = false;
    bool m_ShouldClose = false;

    KeyboardState m_Keyboard{};
};

}
