#include <iostream>
#include <SDL.h>

int main(int argc, char* argv[])
{
    // 初始化 SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    // 创建窗口
    SDL_Window* window = SDL_CreateWindow("SDL Shooter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    // 创建渲染器
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    while(true)
    {
        SDL_Event event;
        if (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                break;
            }
        }

        // 清空渲染器
        SDL_RenderClear(renderer);
        // 设置渲染颜色
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        // 绘制一个红色矩形
        SDL_Rect rect = { 100, 100, 200, 200};
        SDL_RenderFillRect(renderer, &rect);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        // 显示渲染结果
        SDL_RenderPresent(renderer);
    }

    // 清理渲染器
    SDL_DestroyRenderer(renderer);
    // 释放窗口
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
