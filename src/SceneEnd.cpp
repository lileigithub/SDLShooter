#include "SceneEnd.h"
#include "Game.h"
#include "SceneMain.h"

SceneEnd::SceneEnd()
{
}

SceneEnd::~SceneEnd()
{
}

void SceneEnd::init()
{
    titleFont = TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 64);
    bgm = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
    Mix_PlayMusic(bgm, -1);
    if (isTyping)
    {
        if (!SDL_IsTextInputActive())
        {
            // 启动文本输入
            SDL_StartTextInput();
            if (!SDL_IsTextInputActive())
            {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to start text input");
            }
        }
    }
}

void SceneEnd::handleEvents(SDL_Event *event)
{
    // 键入名字
    if (isTyping)
    {
        if (event->type == SDL_TEXTINPUT)
        {
            if (name.length() >= 10)
                return;
            name += event->text.text;
        }
        if (event->type == SDL_KEYDOWN)
        {
            if (event->key.keysym.scancode == SDL_SCANCODE_RETURN)
            {
                // 判断名字是否有值
                if (name.length() <= 0)
                {
                    name = "匿名";
                }
                isTyping = false;
                SDL_StopTextInput();
                game.insertRanking(name);
            }
            if (event->key.keysym.scancode == SDL_SCANCODE_BACKSPACE)
            {
                if (name.length() <= 0)
                    return;
                if ((name.back() & 0b10000000) == 0b10000000)
                {
                    name.pop_back();
                    while ((name.back() & 0b11000000) != 0b11000000)
                    {
                        name.pop_back();
                    }
                }
                name.pop_back();
            }
        }
    }
    else
    {
        if (event->type == SDL_KEYDOWN)
        {
            if (event->key.keysym.scancode == SDL_SCANCODE_J)
            {
                Scene *scene = new SceneMain();
                game.changeScene(scene);
            }
        }
    }
}

void SceneEnd::update(float deltaTime)
{
    blinkTimer += deltaTime;
    if (blinkTimer > 1.0f)
    {
        blinkTimer = 0.0f;
    }
}

void SceneEnd::render()
{
    if (isTyping)
    {
        // 渲染输入名字场景
        renderTypeNameText();
    }
    else
    {
        // 渲染排行榜场景
        renderRankingListText();
    }
}

void SceneEnd::clean()
{
    TTF_CloseFont(titleFont);
    Mix_HaltMusic();
    Mix_FreeMusic(bgm);
}

void SceneEnd::renderTypeNameText()
{
    // 得分
    game.renderTextByRate(titleFont, "你的得分是： " + std::to_string(game.getScore()), 0.5f, 0.2f, 0.6f);
    if (blinkTimer < 0.5f) {
        game.renderTextByRate(titleFont, "Game Over", 0.5f, 0.4f);
    }
    game.renderTextByRate(titleFont, "输入你的名字，按回车键确认：", 0.5f, 0.6f, 0.5f);
    SDL_Rect rect = game.renderTextByRate(titleFont, name, 0.5f, 0.8f, 0.5f);
    // 渲染光标
    if (blinkTimer < 0.3f)
    {
        SDL_Color textColor = {255, 255, 255, 255};
        std::string cursor = "_";
        SDL_Surface *textSurface = TTF_RenderUTF8_Solid(titleFont, cursor.c_str(), textColor);
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(game.getRender(), textSurface);
        SDL_Rect scoreRect;
        if (rect.x == 0) {
            scoreRect = {static_cast<int>(game.getWindowWidth() * 0.5f), static_cast<int>(game.getWindowHeight() * 0.8f - textSurface->h/4),
                              textSurface->w/2, textSurface->h/2};
        } else {
            scoreRect = {rect.x + rect.w, rect.y,
                              textSurface->w/2, textSurface->h/2};
        }
        SDL_RenderCopy(game.getRender(), textTexture, nullptr, &scoreRect);
        // 清理资源
        SDL_DestroyTexture(textTexture);
        SDL_FreeSurface(textSurface);
    }
}

void SceneEnd::renderRankingListText()
{
    auto rankingLiastMap = game.getRankingList();
    game.renderTextByRate(titleFont, "排行榜", 0.5f, 0.2f, 0.9f);
    int i = 0;
    for (auto it = rankingLiastMap.begin(); it != rankingLiastMap.end(); ++it)
    {
        float a = 0.3f + i * 0.05f;
        i++;
        game.renderTextByRate(titleFont, std::to_string(i) + ". " + it->second + ": " + std::to_string(it->first), 0.5f, a, 0.5f);
        if (blinkTimer < 0.5f)
        {
            game.renderTextByRate(titleFont, "按J重新开始游戏", 0.5f, 0.8f, 0.4f);
        }
    }
}
