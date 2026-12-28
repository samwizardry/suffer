// decl
#include <games/bomberman/Game.h>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/simulation/World.h>
#include <suffer/simulation/Components.h>
#include <suffer/platform/Input.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/Components.h>

// target
#include "Constants.h"
#include "CameraController.h"

namespace games::bomberman {

Game::Game() = default;
Game::~Game() = default;

bool Game::onInit(suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Initializing Bomberman...");

    auto& registry = context.world.getRegistry();
    m_camera = registry.create();

    auto& transform = registry.emplace<suffer::simulation::TransformComponent>(m_camera);
    transform.position.z = 5.0f;

    registry.emplace<suffer::simulation::WorldTransformComponent>(m_camera);
    auto& camera = registry.emplace<suffer::client::CameraComponent>(m_camera);
    camera.isPrimary = true;

    registry.emplace<suffer::client::CameraMatricesComponent>(m_camera);

    m_cameraController = suffer::core::createScope<CameraController>(m_camera);

    return true;
}

void Game::onUpdate(suffer::client::ClientContext& context, float deltaTime)
{
    if (context.platform.getMouse().isPressed(suffer::platform::MouseButtons::Right))
    {
        context.platform.setWindowRelativeMouseMode(context.window, true);
    }
    if (context.platform.getMouse().isReleased(suffer::platform::MouseButtons::Right))
    {
        context.platform.setWindowRelativeMouseMode(context.window, false);
    }

    m_cameraController->update(context, deltaTime);
}

void Game::onFixedUpdate([[maybe_unused]] suffer::client::ClientContext& context)
{
}

void Game::onShutdown([[maybe_unused]] suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Shutting down Bomberman...");

    m_cameraController.reset();
    m_camera = suffer::simulation::NullEntity;
}

} // namespace games::bomberman
