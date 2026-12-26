export module games.bomberman.game;

import suffer.core;

import suffer.simulation.world;

import suffer.client.clientcontext;
import suffer.client.application;

namespace games::bomberman {
class CameraController;
}

export namespace games::bomberman {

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

}
