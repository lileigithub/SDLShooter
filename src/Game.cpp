#include <iostream>
#include "Game.h"
#include "SceneMain.h"
#include "SDL.h"
#include "SDL_image.h"
Game::Game()
{
}

Game::~Game()
{
    clean();
}

void Game::run()
{
    while (isRunning)
    {
        SDL_Event event;
        handleEvents(&event);
        update();
        render();
    }
}

void Game::init()
{
    // 初始化 SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return;
    }
    // 初始化窗口
    window = SDL_CreateWindow("SDLShooter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_SHOWN);
    // 初始化渲染器
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // 初始化 SDL_image
    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        std::cerr << "SDL_image initialization failed: " << IMG_GetError() << std::endl;
        return;
    }

    // 初始化场景
    Scene *scene = new SceneMain();
    changeScene(scene);
}

void Game::changeScene(Scene *scene)
{
    if (scene == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "new scene is null, cannot change scene!");
        return;
    }
    if (currentScene != nullptr)
    {
        // 清理当前场景
        currentScene->clean();
        delete currentScene;
    }
    currentScene = scene;
    currentScene->init();
}

void Game::handleEvents(SDL_Event *event)
{
    while (SDL_PollEvent(event))
    {
        // Handle quit event
        if (event->type == SDL_QUIT)
        {
            isRunning = false;
        }
        // 处理场景事件
        currentScene->handleEvents(event);
    }
}

void Game::update()
{
    // 更新场景
    currentScene->update();
}

void Game::render()
{ // 清理渲染器
    SDL_RenderClear(renderer);
    // 渲染场景
    currentScene->render();
    // 更新渲染器
    SDL_RenderPresent(renderer);
}

void Game::clean()
{
    // 释放场景
    currentScene->clean();
    delete currentScene;

    // 释放 SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
