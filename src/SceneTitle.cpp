#include "SceneTitle.h"
#include "Game.h"
#include "SceneMain.h"
#include <SDL.h>

SceneTitle::SceneTitle()
{
}

SceneTitle::~SceneTitle()
{
}

void SceneTitle::init()
{
    titleFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 64);
    bgm = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
    // 设置音乐的音量
    Mix_VolumeMusic(MIX_MAX_VOLUME / 4);
    // 播放背景音
    Mix_PlayMusic(bgm, -1);
}

void SceneTitle::handleEvents(SDL_Event *event)
{
    if (event->type == SDL_KEYDOWN)
    {
        if (event->key.keysym.scancode == SDL_SCANCODE_J)
        {
            Scene *scene = new SceneMain();
            game.changeScene(scene);
        }
    }
    if (event->type == SDL_KEYDOWN)
    {
        if (event->key.keysym.scancode == SDL_SCANCODE_ESCAPE)
        {
            game.setRunning(false);
        }
    }
}

void SceneTitle::update(float deltaTime)
{
    startTextTimer += deltaTime;
    if (startTextTimer >= 1.0f)
    {
        startTextTimer -= 1.0f;
    }
}

void SceneTitle::render()
{
    game.renderTextByRate(titleFont, "SPACE WAR", 0.5f, 0.4f);
    if (startTextTimer <= 0.5f)
    {
        game.renderTextByRate(titleFont, "按J开始,Esc退出", 0.5f, 0.8f, 0.5f);
    }
}

void SceneTitle::clean()
{
    TTF_CloseFont(titleFont);
    if (bgm != nullptr)
    {
        Mix_HaltMusic(); // 停止音乐
        Mix_FreeMusic(bgm);
    }
}