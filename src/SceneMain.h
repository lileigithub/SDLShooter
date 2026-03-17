#pragma once

#include "Scene.h"
#include "Object.h"

class Game;

class SceneMain : public Scene
{
public:
    SceneMain();
    ~SceneMain();;
    void init() override;
    void handleEvents(SDL_Event* event) override;
    void update() override;
    void render() override;
    void clean() override;
private:
    Game* game;
    Player player;
    SDL_Texture *playerTexture;
};