#pragma once

#include "Scene.h"
#include "SDL.h"

class Game
{
private:
    Game();
    //禁用复制构造函数和赋值运算符
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    //禁用移动构造函数
    Game(Game&&) = delete;
    //禁用移动赋值运算符
    Game& operator=(Game&&) = delete;


    bool isRunning = true;
    Scene* currentScene = nullptr;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int windowWidth = 600;
    int windowHeight = 800;
public:

    SDL_Window* getWindow() const { return window; }
    SDL_Renderer* getRenderer() const { return renderer; }
    int getWindowWidth() const { return windowWidth; }
    int getWindowHeight() const { return windowHeight; }

    ~Game();
    void run();
    void init();
    void changeScene(Scene *scene);
    void clean();

    void handleEvents(SDL_Event* event);
    void update();
    void render();
    static Game& getInstance()
    {
        static Game instance;
        return instance;
    }
};
