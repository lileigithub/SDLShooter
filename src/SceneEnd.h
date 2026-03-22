#pragma once
#include "Scene.h"
#include "SDL_mixer.h"
#include "SDL_ttf.h"
#include "string"

class SceneEnd : public Scene
{
public:
    SceneEnd();
    ~SceneEnd();

    void init() override;
    void handleEvents(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;

private:
    bool isTyping = true;
    TTF_Font *titleFont;
    Mix_Music * bgm;
    std::string name = "";
    float blinkTimer = 0.0f;

    void renderTypeNameText();
    void renderRankingListText();
};