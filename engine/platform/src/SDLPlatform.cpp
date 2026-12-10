// decl
#include "SDLPlatform.h"

// std
#include <algorithm>
#include <memory>

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Log.h>

// target
#include "suffer/platform/IPlatform.h"
#include "suffer/platform/IWindow.h"
#include "Constants.h"
#include "SDLWindow.h"

namespace suffer::platform {

std::unique_ptr<SDLPlatform> SDLPlatform::Create()
{
    auto platform = std::unique_ptr<SDLPlatform>(new SDLPlatform());
    if (!platform->Init())
    {
        return nullptr;
    }
    return platform;
}

bool SDLPlatform::Init()
{
    m_VideoInitialized = SDL_InitSubSystem(SDL_INIT_VIDEO);
    if (!m_VideoInitialized)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_InitSubSystem failed: {}", SDL_GetError());
        return false;
    }

    return true;
}

SDLPlatform::~SDLPlatform()
{
    if (m_VideoInitialized)
    {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }
}

std::unique_ptr<IWindow> SDLPlatform::CreateWindow(const WindowDesc& desc)
{
    return SDLWindow::Create(desc);
}

void SDLPlatform::PollEvents()
{
    m_Keyboard.PrevKeys = m_Keyboard.Keys;

    SDL_Event event{};
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT ||
            event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
        {
            m_ShouldClose = true;
        }
    }

    int numkeys = 0;
    const bool* keys = SDL_GetKeyboardState(&numkeys);
    const int count = std::min(numkeys, KeyboardState::KeyCount);
    std::copy_n(keys, count, m_Keyboard.Keys.begin());
}

std::unique_ptr<IPlatform> CreatePlatform()
{
    return SDLPlatform::Create();
}

}
