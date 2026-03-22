#pragma once

#include "Scene.h"
#include <SDL_ttf.h>
#include <string>
#include <SDL_mixer.h>

class SceneTitle : public Scene
{
public:
    SceneTitle();
    ~SceneTitle();

    void init() override;
    void handleEvents(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;

private:
    TTF_Font *titleFont;
    Mix_Music * bgm;
    float startTextTimer = 0.0f;
};