#pragma once

#include <suffer/client/ClientContext.h>
#include <suffer/client/IApplication.h>
#include <suffer/core/Core.h>
#include <suffer/simulation/World.h>

namespace games::bomberman {

class CameraController;

class Game final : public suffer::client::IApplication
{
private:
    suffer::simulation::Entity m_camera{ suffer::simulation::NullEntity };
    suffer::core::Scope<CameraController> m_cameraController;

public:
    Game();
    ~Game() override;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    [[nodiscard]] bool onInit(suffer::client::ClientContext& context) override;
    void onUpdate(suffer::client::ClientContext& context, float deltaTime) override;
    void onFixedUpdate(suffer::client::ClientContext& context) override;
    void onShutdown(suffer::client::ClientContext& context) override;
};

} // namespace games::bomberman
