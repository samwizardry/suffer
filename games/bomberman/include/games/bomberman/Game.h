#pragma once

// deps
#include <suffer/client/ClientContext.h>
#include <suffer/client/IApplication.h>

namespace games::bomberman {

class Game final : public suffer::client::IApplication
{
public:
    Game() = default;
    ~Game() override = default;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    [[nodiscard]] bool onInit(suffer::client::ClientContext& context) override;
    void onUpdate(suffer::client::ClientContext& context, float deltaTime) override;
    void onFixedUpdate(suffer::client::ClientContext& context) override;
    void onShutdown(suffer::client::ClientContext& context) override;
};

}
