#pragma once

#include "Object.h"
#include "Scene.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <map>
#include <string>

class Game
{
private:
    Game();
    // 禁用复制构造函数和赋值运算符
    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;
    // 禁用移动构造函数
    Game(Game &&) = delete;
    // 禁用移动赋值运算符
    Game &operator=(Game &&) = delete;

    bool isRunning = true;
    Scene *currentScene = nullptr;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int windowWidth = 600;
    int windowHeight = 800;

    int FPS = 60;
    Uint32 frameTime = 1000 / FPS;
    // 帧间隔时间，单位为秒
    float deltaTime = frameTime / 1000.0f;

    Background nearStarTemplate;
    Background farStarTemplate;
    int score = 0;
    std::multimap<int, std::string, std::greater<int>> rankingLiastMap;

public:
    static Game &getInstance()
    {
        static Game instance;
        return instance;
    }

    ~Game();
    void init();
    void run();
    void changeScene(Scene *scene);
    void clean();

    void handleEvents(SDL_Event *event);
    void update();
    void render();

    SDL_Window *getWindow() const { return window; }
    SDL_Renderer *getRender() const { return renderer; }
    int getWindowWidth() const { return windowWidth; }
    int getWindowHeight() const { return windowHeight; }
    int getFPS() const { return FPS; }
    int getScore() const { return score; }
    int setScore(int newscore) { return this->score = newscore; }
    void insertRanking(std::string name);
    std::multimap<int, std::string, std::greater<int>> getRankingList() { return rankingLiastMap; }
    void setRunning(bool newIsRunning) { this->isRunning = newIsRunning; }

    SDL_Rect renderTextByRate(TTF_Font *font, std::string text,
                              float xRate, float yRate, float scale = 1);
    void saveData();
    void loadData();
};
