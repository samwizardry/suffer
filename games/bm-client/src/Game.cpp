// decl
#include <games/bm/client/Game.h>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/simulation/World.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/platform/Input.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/Components.h>
#include <suffer/client/RenderTime.h>

// target
#include "Constants.h"
#include "CameraController.h"

namespace games::bm::client {

Game::Game() = default;
Game::~Game() = default;

bool Game::onInit(suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Initializing Bomberman...");

    m_camera = context.world.createEntity();

    auto& transform = context.world.emplace<suffer::simulation::TransformComponent>(m_camera);
    transform.position.z = 5.0f;

    context.world.emplace<suffer::simulation::WorldTransformComponent>(m_camera);
    context.world.emplace<suffer::client::CameraComponent>(m_camera);
    context.world.emplace<suffer::client::PrimaryCameraTagComponent>(m_camera);

    context.world.emplace<suffer::client::CameraMatricesComponent>(m_camera);

    m_cameraController = suffer::core::createScope<CameraController>(m_camera);

    return true;
}

void Game::onUpdate(suffer::client::ClientContext& context, const suffer::client::RenderTime& time)
{
    if (context.platform.getMouse().isPressed(suffer::platform::MouseButtons::Right))
    {
        context.platform.setWindowRelativeMouseMode(context.window, true);
    }
    if (context.platform.getMouse().isReleased(suffer::platform::MouseButtons::Right))
    {
        context.platform.setWindowRelativeMouseMode(context.window, false);
    }

    m_cameraController->update(context, time.frameDtF());
}

void Game::onFixedUpdate([[maybe_unused]] suffer::client::ClientContext& context, const suffer::simulation::SimulationTime& time)
{
}

void Game::onShutdown([[maybe_unused]] suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Shutting down Bomberman...");

    m_cameraController.reset();
    m_camera = suffer::simulation::NullEntity;
}

}
