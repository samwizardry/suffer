#pragma once

// deps
#include <suffer/core/Core.h>
#include <suffer/simulation/World.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/IApplication.h>
#include <suffer/client/RenderTime.h>

namespace games::bm::client {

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
    void onUpdate(suffer::client::ClientContext& context, const suffer::client::RenderTime& time) override;
    void onFixedUpdate(suffer::client::ClientContext& context, const suffer::simulation::SimulationTime& time) override;
    void onShutdown(suffer::client::ClientContext& context) override;
};

}
