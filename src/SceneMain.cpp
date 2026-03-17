#include "SceneMain.h"
#include "Object.h"
#include "SDL_image.h"
#include "Game.h"

SceneMain::SceneMain() : game(&Game::getInstance())
{
}

SceneMain::~SceneMain()
{
    clean();
}

void SceneMain::init()
{
    // 加载玩家纹理
    playerTexture = IMG_LoadTexture(game->getRenderer(), "assets/image/SpaceShip.png");
    if (playerTexture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load player image: %s\n", IMG_GetError());
        return;
    }
    // 宽高设置为playerTexture的宽高
    SDL_QueryTexture(playerTexture, nullptr, nullptr, &player.width, &player.height);
    player.width /= 4;
    player.height /= 4;
    player.position.x = game->getWindowWidth() / 2.0f - player.width / 2;
    player.position.y = game->getWindowHeight() - player.height - 50;
}

void SceneMain::handleEvents(SDL_Event *event)
{
}

void SceneMain::update()
{
}

void SceneMain::render()
{
    // 绘制玩家
    SDL_Rect imgRect = {static_cast<int>(player.position.x), static_cast<int>(player.position.y), player.width, player.height};
    SDL_RenderCopy(game->getRenderer(), playerTexture, nullptr, &imgRect);
}

void SceneMain::clean()
{
    // 释放图片纹理
    SDL_DestroyTexture(playerTexture);
    IMG_Quit();
}
