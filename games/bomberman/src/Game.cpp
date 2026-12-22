// decl
#include "games/bomberman/Game.h"

// deps
#include <suffer/core/Log.h>
#include <suffer/client/ClientContext.h>

// target
#include "Constants.h"

namespace games::bomberman {

bool Game::onInit(suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Initializing Bomberman...");
    return true;
}

void Game::onUpdate(suffer::client::ClientContext& context, float deltaTime)
{
}

void Game::onFixedUpdate(suffer::client::ClientContext& context)
{
}

void Game::onShutdown(suffer::client::ClientContext& context)
{
    SUFFER_LOG_INFO(BombermanLogCategory, "Shutting down Bomberman...");
}

}
