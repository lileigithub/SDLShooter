#include <iostream>

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

#include "Game.h"
#include "SceneMain.h"

Game::Game() {}

Game::~Game()
{
    clean();
}

void Game::run()
{
    while (isRunning)
    {
        // 获取当前时间戳
        Uint32 frameStart = SDL_GetTicks();

        SDL_Event event;
        handleEvents(&event);
        update();
        render();

        Uint32 diff = SDL_GetTicks() - frameStart;
        // 计算帧间隔时间
        if (diff < frameTime)
        {
            SDL_Delay(frameTime - diff);
            // 转换为秒
            deltaTime = frameTime / 1000.0f;
        }
        else
        {
            deltaTime = diff / 1000.0f;
        }
    }
}

void Game::init()
{
    // 初始化 SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                     "SDL could not initialize! SDL_Error: %s\n",
                     SDL_GetError());
        return;
    }

    // 初始化窗口
    window = SDL_CreateWindow("SDLShooter",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              windowWidth,
                              windowHeight,
                              SDL_WINDOW_SHOWN);

    // 禁止文本输入，避免中文输入法影响按键检测
    SDL_StopTextInput();

    // 初始化渲染器
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // 初始化 SDL_image
    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                     "SDL_image could not initialize: %s\n",
                     SDL_GetError());
        return;
    }

    // 初始化 SDL_mixer
    if (Mix_Init(MIX_INIT_MP3 || MIX_INIT_OGG) == 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                     "SDL_mixer could not initialize: %s\n",
                     SDL_GetError());
        return;
    }
    // 打开音频设备
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        SDL_LogError(
            SDL_LOG_CATEGORY_ERROR, "could not open audio: %s\n", SDL_GetError());
        return;
    }
    // 初始化 SDL_ttf
    if (TTF_Init())
    {
        SDL_LogError(
            SDL_LOG_CATEGORY_ERROR, "SDL_ttf could not initialize: %s\n", SDL_GetError());
        return;
    }

    // 初始化背景
    nearStarTemplate.texture = IMG_LoadTexture(renderer, "assets/image/Stars-A.png");
    SDL_QueryTexture(nearStarTemplate.texture,
                     NULL,
                     NULL,
                     &nearStarTemplate.width,
                     &nearStarTemplate.height);
    nearStarTemplate.width = nearStarTemplate.width / 2;
    nearStarTemplate.offset = -static_cast<float>(nearStarTemplate.height);

    farStarTemplate.texture = IMG_LoadTexture(renderer, "assets/image/Stars-B.png");
    SDL_QueryTexture(farStarTemplate.texture,
                     NULL,
                     NULL,
                     &farStarTemplate.width,
                     &farStarTemplate.height);
    farStarTemplate.width = farStarTemplate.width / 2;
    farStarTemplate.offset = -static_cast<float>(farStarTemplate.height);
    farStarTemplate.speed = 10;

    // 初始化场景
    Scene *scene = new SceneMain();
    changeScene(scene);
}

void Game::changeScene(Scene *scene)
{
    if (scene == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                     "new scene is null, cannot change scene!");
        return;
    }
    if (currentScene != nullptr)
    {
        // 清理当前场景
        currentScene->clean();
        delete currentScene;
        currentScene = nullptr;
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
    // 更新背景
    if (nearStarTemplate.offset > 0)
    {
        nearStarTemplate.offset = -static_cast<float>(nearStarTemplate.height);
    }
    else
    {
        nearStarTemplate.offset += nearStarTemplate.speed * deltaTime;
    }

    if (farStarTemplate.offset > 0)
    {
        farStarTemplate.offset = -static_cast<float>(farStarTemplate.height);
    }
    else
    {
        farStarTemplate.offset += farStarTemplate.speed * deltaTime;
    }
    // 更新场景
    currentScene->update(deltaTime);
}

void Game::render()
{ // 清理渲染器
    SDL_RenderClear(renderer);
    // 渲染背景
    for (int y = static_cast<int>(nearStarTemplate.offset); y < windowHeight; y += nearStarTemplate.height)
    {
        for (int x = 0; x < windowWidth; x += nearStarTemplate.width)
        {
            SDL_Rect dstRect = {x, y, nearStarTemplate.width, nearStarTemplate.height};
            SDL_RenderCopy(renderer, nearStarTemplate.texture, NULL, &dstRect);
        }
    }
    for (int y = static_cast<int>(farStarTemplate.offset); y < windowHeight; y += farStarTemplate.height)
    {
        for (int x = 0; x < windowWidth; x += farStarTemplate.width)
        {
            SDL_Rect dstRect = {x, y, farStarTemplate.width, farStarTemplate.height};
            SDL_RenderCopy(renderer, farStarTemplate.texture, NULL, &dstRect);
        }
    }
    // 渲染场景
    currentScene->render();
    // 更新渲染器
    SDL_RenderPresent(renderer);
}

void Game::clean()
{
    /* if (currentScene != nullptr)
    {
        // 释放场景
        currentScene->clean();
        delete currentScene;
        currentScene = nullptr;
    } */

    // 释放音频
    Mix_CloseAudio();
    // 释放SDL_mixer
    Mix_Quit();

    // 释放SDL_image
    IMG_Quit();

    // 释放ttf
    TTF_Quit();

    // 释放背景
    SDL_DestroyTexture(nearStarTemplate.texture);
    SDL_DestroyTexture(farStarTemplate.texture);

    // 释放 SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
