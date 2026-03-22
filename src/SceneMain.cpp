#include <thread>

#include "Game.h"
#include "Object.h"
#include "SceneEnd.h"
#include "SceneMain.h"
#include "SceneTitle.h"

SceneMain::SceneMain()
{
}

SceneMain::~SceneMain()
{
    clean();
}

void SceneMain::init()
{
    // 加载玩家纹理
    player.texture = IMG_LoadTexture(game.getRender(), "assets/image/SpaceShip.png");
    if (player.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load player image: %s\n", IMG_GetError());
        return;
    }
    // 宽高设置为playerTexture的宽高
    SDL_QueryTexture(player.texture, nullptr, nullptr, &player.width, &player.height);
    player.width /= 4;
    player.height /= 4;
    player.position.x = game.getWindowWidth() / 2.0f - player.width / 2;
    player.position.y = static_cast<float>(game.getWindowHeight() - player.height - 50);

    // 加载玩家子弹纹理
    bulletOfPlayerTemplate.texture = IMG_LoadTexture(game.getRender(), "assets/image/laser-1.png");
    if (bulletOfPlayerTemplate.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load bullet image: %s\n", IMG_GetError());
        return;
    }
    SDL_QueryTexture(bulletOfPlayerTemplate.texture, nullptr, nullptr, &bulletOfPlayerTemplate.width,
                     &bulletOfPlayerTemplate.height);
    bulletOfPlayerTemplate.width /= 4;
    bulletOfPlayerTemplate.height /= 4;

    // 加载敌人纹理
    enemyTemplate.texture = IMG_LoadTexture(game.getRender(), "assets/image/insect-2.png");
    if (enemyTemplate.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load enemy image: %s\n", IMG_GetError());
        return;
    }
    SDL_QueryTexture(enemyTemplate.texture, nullptr, nullptr, &enemyTemplate.width, &enemyTemplate.height);
    enemyTemplate.width /= 4;
    enemyTemplate.height /= 4;

    gen = std::mt19937(std::random_device{}());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    // 初始化敌人子弹模板
    bulletOfEnemyTemplate.texture = IMG_LoadTexture(game.getRender(), "assets/image/bullet-2.png");
    if (bulletOfEnemyTemplate.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load enemy bullet image: %s\n", IMG_GetError());
        return;
    }
    SDL_QueryTexture(bulletOfEnemyTemplate.texture, nullptr, nullptr, &bulletOfEnemyTemplate.width,
                     &bulletOfEnemyTemplate.height);
    bulletOfEnemyTemplate.width /= 4;
    bulletOfEnemyTemplate.height /= 4;

    // 加载爆炸特效纹理
    explosionTemplate.texture = IMG_LoadTexture(game.getRender(), "assets/effect/explosion.png");
    if (explosionTemplate.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load explosion image: %s\n", IMG_GetError());
        return;
    }
    SDL_QueryTexture(explosionTemplate.texture, nullptr, nullptr, &explosionTemplate.width, &explosionTemplate.height);
    explosionTemplate.totalFrames = explosionTemplate.width / explosionTemplate.height;
    explosionTemplate.width = explosionTemplate.height;

    // 初始化生命道具模板
    itemLifeTemplate.texture = IMG_LoadTexture(game.getRender(), "assets/image/bonus_life.png");
    if (itemLifeTemplate.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load item image: %s\n", IMG_GetError());
        return;
    }
    SDL_QueryTexture(itemLifeTemplate.texture, nullptr, nullptr, &itemLifeTemplate.width, &itemLifeTemplate.height);
    itemLifeTemplate.width /= 4;
    itemLifeTemplate.height /= 4;
    // 载入背景音文件
    bgm = Mix_LoadMUS("assets/music/06_Battle_in_Space_Intro.ogg");
    // 设置音乐的音量
    Mix_VolumeMusic(MIX_MAX_VOLUME / 4);
    // 播放背景音
    Mix_PlayMusic(bgm, -1);
    // 载入音效
    chuckMap[PLAYER_SHOOT_CHUCK] = Mix_LoadWAV("assets/sound/laser_shoot4.wav");
    chuckMap[ENEMY_SHOOT_CHUCK] = Mix_LoadWAV("assets/sound/xs_laser.wav");
    chuckMap[PLAYER_EXPLOSION_CHUCK] = Mix_LoadWAV("assets/sound/explosion1.wav");
    chuckMap[ENEMY_EXPLOSION_CHUCK] = Mix_LoadWAV("assets/sound/explosion3.wav");
    chuckMap[PLAYER_GET_ITEM_CHUCK] = Mix_LoadWAV("assets/sound/eff5.wav");
    chuckMap[HITED_CHUCK] = Mix_LoadWAV("assets/sound/eff11.wav");
    // 设置音效的channel数
    Mix_AllocateChannels(32);
    // 设置音效的音量
    Mix_Volume(-1, MIX_MAX_VOLUME / 8);

    healthTexture = IMG_LoadTexture(game.getRender(), "assets/image/Health UI Black.png");

    scoreFont = TTF_OpenFont("assets/font/VonwaonBitmap-12px.ttf", 24);
}

void SceneMain::handleEvents(SDL_Event *event)
{
    if (event->type == SDL_KEYDOWN)
    {
        if (event->key.keysym.scancode == SDL_SCANCODE_ESCAPE)
        {
            Scene *scene = new SceneTitle();
            game.changeScene(scene);
        }
    }
}

void SceneMain::update(float deltaTime)
{
    keyboardControl(deltaTime);
    // 更新玩家子弹的位置
    updateBulletsOfPlayer(deltaTime);
    // 生成敌人
    spawnEnemy();
    // 更新敌人位置
    updateEnemies(deltaTime);
    // 更新敌人子弹位置
    updateBulletsOfEnemy(deltaTime);
    // 更新玩家状态
    updatePlayer();
    // 更新物品
    updateItems(deltaTime);
    // 更新爆炸特效
    updateExplosions(deltaTime);
    if (gameTipTimer <= 3.0f) {
        gameTipTimer += deltaTime;
    }
    blinkTimer += deltaTime;
    if (blinkTimer >= 1.0f) {
        blinkTimer = 0.0f;
    }
    if (!player.isAlive)
    {
        toEndTimer += deltaTime;
        if (toEndTimer > 2.0f)
        {
            game.setScore(score);
            // 进入结束场景
            auto *scene = new SceneEnd();
            game.changeScene(scene); // 放在最后，不然删除当前场景再执行后面的代码会报错，因为场景不存在了。
        }
    }
}

void SceneMain::render()
{
    // 渲染玩家子弹
    renderBulletsOfPlayer();
    // 渲染敌人子弹
    renderBulletsOfEnemy();
    // 渲染敌人
    renderEnemies();
    // 绘制玩家
    if (player.isAlive)
    {
        SDL_Rect imgRect = {static_cast<int>(player.position.x), static_cast<int>(player.position.y), player.width,
                            player.height};
        SDL_RenderCopy(game.getRender(), player.texture, nullptr, &imgRect);
    }
    // 渲染物品
    renderItems();
    // 渲染爆炸特效
    renderExplosions();
    // 渲染UI
    renderUI();
}

void SceneMain::clean()
{
    // 立即停止音频（必须在主线程执行，快速操作）
    if (bgm != nullptr)
    {
        Mix_HaltMusic(); // 停止音乐
    }
    Mix_HaltChannel(-1); // 停止所有音效 channel

    // 准备音频和字体资源异步释放
    AudioAndFontResources afResources;
    afResources.bgm = bgm;
    afResources.chuckMap = std::move(chuckMap);
    afResources.scoreFont = scoreFont;

    // 清空指针，避免重复释放
    bgm = nullptr;
    chuckMap.clear();
    scoreFont = nullptr;

    // 启动后台线程异步释放音频和字体（慢操作）
    std::thread(cleanAudioAndFontAsync, std::move(afResources)).detach();

    // 同步释放纹理和游戏对象（快速操作）
    // 释放图片纹理
    if (player.texture != nullptr)
    {
        SDL_DestroyTexture(player.texture);
    }
    if (bulletOfPlayerTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(bulletOfPlayerTemplate.texture);
    }
    // 释放敌人纹理
    if (enemyTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(enemyTemplate.texture);
    }
    // 释放敌人子弹纹理
    if (bulletOfEnemyTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(bulletOfEnemyTemplate.texture);
    }
    // 释放爆炸特效纹理
    if (explosionTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(explosionTemplate.texture);
    }
    // 释放玩家子弹
    for (auto &bullet : bulletListOfPlayer)
    {
        delete bullet;
    }
    bulletListOfPlayer.clear();

    // 释放敌人
    for (auto &enemy : enemyList)
    {
        delete enemy;
    }
    enemyList.clear();

    // 释放敌人子弹
    for (auto &bullet : bulletListOfEnemy)
    {
        delete bullet;
    }
    bulletListOfEnemy.clear();

    // 释放爆炸特效
    for (auto &explosion : explosionList)
    {
        delete explosion;
    }
    explosionList.clear();

    // 释放生命道具
    for (auto &item : itemList)
    {
        delete item;
    }
    itemList.clear();
    // 释放生命值UI
    if (healthTexture != nullptr)
    {
        SDL_DestroyTexture(healthTexture);
    }
}

void SceneMain::cleanAudioAndFontAsync(AudioAndFontResources resources)
{
    // 释放背景音
    if (resources.bgm != nullptr)
    {
        Mix_FreeMusic(resources.bgm);
    }

    // 释放音效
    for (auto &it : resources.chuckMap)
    {
        if (it.second != nullptr)
        {
            Mix_FreeChunk(it.second);
        }
    }
    resources.chuckMap.clear();
    // 释放字体
    if (resources.scoreFont != nullptr)
    {
        TTF_CloseFont(resources.scoreFont);
    }
}

void SceneMain::keyboardControl(float deltaTime)
{
    if (!player.isAlive)
    {
        return; // 如果玩家已死亡，则不处理键盘输入
    }
    const Uint8 *keyboardState = SDL_GetKeyboardState(nullptr);
    float distance = player.speed * deltaTime;
    if (keyboardState[SDL_SCANCODE_LEFT] && player.position.x > 0)
    {
        player.position.x -= distance;
    }
    if (keyboardState[SDL_SCANCODE_RIGHT] && player.position.x < game.getWindowWidth() - player.width)
    {
        player.position.x += distance;
    }
    if (keyboardState[SDL_SCANCODE_UP] && player.position.y > 0)
    {
        player.position.y -= distance;
    }
    if (keyboardState[SDL_SCANCODE_DOWN] && player.position.y < game.getWindowHeight() - player.height)
    {
        player.position.y += distance;
    }
    if (keyboardState[SDL_SCANCODE_J])
    {
        if (SDL_GetTicks() - player.lastShootTime >= player.shootCooldown)
        {
            shootByPlayer();
            player.lastShootTime = SDL_GetTicks();
        }
    }
}

void SceneMain::shootByPlayer()
{
    auto newBullet = new BulletOfPlayer(bulletOfPlayerTemplate);
    newBullet->position.x = player.position.x + player.width / 2.0f - newBullet->width / 2.0f;
    newBullet->position.y = player.position.y;
    bulletListOfPlayer.push_back(newBullet);
    Mix_PlayChannel(-1, chuckMap[PLAYER_SHOOT_CHUCK], 0);
}

void SceneMain::shootByEnemy(Enemy *enemy)
{
    if (enemy -> position.y <= 10) return; // 防止敌人子弹从屏幕上方飞出,会直接被消除。
    auto newBullet = new BulletOfEnemy(bulletOfEnemyTemplate);
    newBullet->position.x = enemy->position.x + enemy->width / 2.0f - newBullet->width / 2.0f;
    newBullet->position.y = enemy->position.y + enemy->height / 2.0f - newBullet->height / 2.0f;
    
    float x = player.position.x + player.width / 2.0f - (enemy->position.x + enemy->width / 2.0f);
    float y = player.position.y + player.height / 2.0f - (enemy->position.y + enemy->height / 2.0f);
    float length = sqrt(x * x + y * y);
    
    newBullet->direction.x = x / length;
    newBullet->direction.y = y / length;
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Enemy shoot bullet");
    Mix_PlayChannel(-1, chuckMap[ENEMY_SHOOT_CHUCK], 0);

    bulletListOfEnemy.push_back(newBullet);
}

void SceneMain::updateBulletsOfPlayer(float deltaTime)
{
    for (auto it = bulletListOfPlayer.begin(); it != bulletListOfPlayer.end();)
    {
        BulletOfPlayer *bullet = *it;
        bullet->position.y -= bullet->speed * deltaTime;
        // 如果子弹飞出屏幕，则删除子弹
        if (outOfWindow(&(bullet->position), bullet->width, bullet->height))
        {
            delete bullet;
            it = bulletListOfPlayer.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void SceneMain::renderBulletsOfPlayer()
{
    for (const auto &bullet : bulletListOfPlayer)
    {
        SDL_Rect imgRect = {static_cast<int>(bullet->position.x), static_cast<int>(bullet->position.y), bullet->width,
                            bullet->height};
        SDL_RenderCopy(game.getRender(), bullet->texture, nullptr, &imgRect);
    }
}

void SceneMain::spawnEnemy()
{
    // 1s内随机生成一个敌人，也就是每帧有一定概率（1/FPS）生成敌人
    if (dis(gen) > 1.0f / game.getFPS())
    {
        return;
    }
    // 随机位置生成敌人
    Enemy *newEnemy = new Enemy(enemyTemplate);
    newEnemy->position.x = dis(gen) * (game.getWindowWidth() - newEnemy->width);
    newEnemy->position.y = -static_cast<float>(newEnemy->height);
    enemyList.push_back(newEnemy);
}

void SceneMain::updateEnemies(float deltaTime)
{
    SDL_Rect playerRect;
    if (player.isAlive)
    {
        playerRect = {static_cast<int>(player.position.x), static_cast<int>(player.position.y), player.width,
                      player.height};
    }
    for (auto it = enemyList.begin(); it != enemyList.end();)
    {
        Enemy *enemy = *it;
        enemy->position.y += enemy->speed * deltaTime;
        // 如果敌人飞出屏幕，则删除敌人
        if (outOfWindow(&(enemy->position), enemy->width, enemy->height))
        {
            delete enemy;
            it = enemyList.erase(it);
        }
        else
        {
            SDL_Rect enemyRect = {static_cast<int>(enemy->position.x), static_cast<int>(enemy->position.y),
                                  enemy->width, enemy->height};
            // 玩家子弹击中敌人
            bool isEnemyDeleted = false;
            for (auto bulletIt = bulletListOfPlayer.begin(); bulletIt != bulletListOfPlayer.end();)
            {
                BulletOfPlayer *bullet = *bulletIt;
                SDL_Rect bulletRect = {static_cast<int>(bullet->position.x), static_cast<int>(bullet->position.y),
                                       bullet->width, bullet->height};

                if (SDL_HasIntersection(&enemyRect, &bulletRect))
                {
                    enemy->currentHealth -= bullet->damage;
                    if (enemy->currentHealth <= 0)
                    {
                        // 删除敌人
                        destroyEnemy(enemy);
                        it = enemyList.erase(it);
                        isEnemyDeleted = true;
                    }
                    // 删除子弹
                    delete bullet;
                    bulletIt = bulletListOfPlayer.erase(bulletIt);
                    Mix_PlayChannel(-1, chuckMap[HITED_CHUCK], 0);
                    continue; // 继续检查下一个子弹
                }
                ++bulletIt;
            }
            if (isEnemyDeleted)
            {
                continue; // 如果敌人已被删除，跳过后续逻辑
            }
            // 玩家碰撞到敌人
            if (player.isAlive && SDL_HasIntersection(&playerRect, &enemyRect))
            {
                player.currentHealth -= 1;
                // 删除敌人
                destroyEnemy(enemy);
                it = enemyList.erase(it);
                Mix_PlayChannel(-1, chuckMap[HITED_CHUCK], 0);
                continue; // 跳过后续逻辑，继续检查下一个敌人
            }
            Uint32 currentTime = SDL_GetTicks();
            // 玩家死亡，则敌人不射击
            if (player.isAlive && (currentTime - enemy->lastShootTime >= enemy->shootCooldown))
            {
                shootByEnemy(enemy);
                enemy->lastShootTime = currentTime;
            }
            ++it;
        }
    }
}

void SceneMain::renderEnemies()
{
    for (const auto &enemy : enemyList)
    {
        SDL_Rect imgRect = {static_cast<int>(enemy->position.x), static_cast<int>(enemy->position.y), enemy->width,
                            enemy->height};
        SDL_RenderCopy(game.getRender(), enemy->texture, nullptr, &imgRect);
    }
}

void SceneMain::updateBulletsOfEnemy(float deltaTime)
{
    for (auto it = bulletListOfEnemy.begin(); it != bulletListOfEnemy.end();)
    {
        BulletOfEnemy *bullet = *it;
        bullet->position.x += bullet->direction.x * bullet->speed * deltaTime;
        bullet->position.y += bullet->direction.y * bullet->speed * deltaTime;
        // 如果子弹飞出屏幕，则删除子弹
        if (outOfWindow(&(bullet->position), bullet->width, bullet->height))
        {
            delete bullet;
            it = bulletListOfEnemy.erase(it);
            continue;
        }
        SDL_Rect bulletRect = {static_cast<int>(bullet->position.x), static_cast<int>(bullet->position.y),
                               bullet->width, bullet->height};
        SDL_Rect playerRect = {static_cast<int>(player.position.x), static_cast<int>(player.position.y), player.width,
                               player.height};
        // 敌人子弹击中玩家
        if (player.isAlive && SDL_HasIntersection(&bulletRect, &playerRect))
        {
            player.currentHealth -= bullet->damage;
            delete bullet;
            it = bulletListOfEnemy.erase(it);
            Mix_PlayChannel(-1, chuckMap[HITED_CHUCK], 0);
            continue;
        }
        ++it;
    }
}

void SceneMain::renderBulletsOfEnemy()
{
    for (const auto &bullet : bulletListOfEnemy)
    {
        SDL_Rect imgRect = {static_cast<int>(bullet->position.x), static_cast<int>(bullet->position.y), bullet->width,
                            bullet->height};
        float angle = static_cast<float>((bullet->direction.y, bullet->direction.x) * 180.0f / M_PI -
                                         90.0f); // 计算旋转角度，调整为子弹朝向
        SDL_RenderCopyEx(game.getRender(), bullet->texture, nullptr, &imgRect, angle, nullptr, SDL_FLIP_VERTICAL);
    }
}

void SceneMain::destroyEnemy(Enemy *enemy)
{
    explosionAt(&(enemy->position), enemy->width, enemy->height);
    createItem(&(enemy->position));
    delete enemy;
    Mix_PlayChannel(-1, chuckMap[ENEMY_EXPLOSION_CHUCK], 0);
    // 得分
    score += 10;
}

void SceneMain::createItem(const SDL_FPoint *position)
{
    // 50%的概率生成生命道具
    if (dis(gen) <= 0.5f)
    {
        Item *newItem = new Item(itemLifeTemplate);
        newItem->position.x = position->x + itemLifeTemplate.width / 2.0f - newItem->width / 2.0f;
        newItem->position.y = position->y + itemLifeTemplate.height / 2.0f - newItem->height / 2.0f;
        newItem->type = ItemType::Life;
        // 随机弧度，  随机数 * 360 度 = 随机数 * 2*PI 弧度
        float randomRadian = static_cast<float>(dis(gen) * 2.0f * M_PI);
        newItem->direction.x = cos(randomRadian);
        newItem->direction.y = sin(randomRadian);
        itemList.push_back(newItem);
    }
}

void SceneMain::updatePlayer()
{
    if (!player.isAlive)
    {
        return; // 如果玩家已死亡，则不更新玩家状态
    }
    if (player.currentHealth <= 0)
    {
        player.isAlive = false;
        // TODO 在这里添加玩家死亡的处理逻辑
        explosionAt(&player.position, player.width, player.height);
        // 玩家爆炸音效
        Mix_PlayChannel(-1, chuckMap[PLAYER_EXPLOSION_CHUCK], 0);
    }
}

void SceneMain::explosionAt(const SDL_FPoint *position, int width, int height)
{
    Explosion *newExplosion = new Explosion(explosionTemplate);
    newExplosion->position.x = position->x + width / 2.0f - newExplosion->width / 2.0f;
    newExplosion->position.y = position->y + height / 2.0f - newExplosion->height / 2.0f;
    newExplosion->startTime = SDL_GetTicks();
    explosionList.push_back(newExplosion);
}

void SceneMain::updateExplosions(float)
{
    Uint32 currentTime = SDL_GetTicks();
    for (auto it = explosionList.begin(); it != explosionList.end();)
    {
        Explosion *explosion = *it;
        // 计算当前动画帧 = 当前播放了多长时间 /动画每帧的时间 / 1000 （换算为秒）
        // 动画每帧的时间 = 1 / 爆炸动画帧数，所以当前动画帧 = (当前时间 -
        // 爆炸开始时间) * 爆炸动画帧数 / 1000
        explosion->currentFrame = (currentTime - explosion->startTime) * explosion->FPS / 1000;
        if (explosion->currentFrame >= explosion->totalFrames)
        {
            delete explosion;
            it = explosionList.erase(it);
            continue;
        }
        ++it;
    }
}

void SceneMain::renderExplosions()
{
    for (const auto &explosion : explosionList)
    {
        SDL_Rect srcRect = {explosion->currentFrame * explosion->height, 0, explosion->width, explosion->height};
        SDL_Rect dstRect = {static_cast<int>(explosion->position.x), static_cast<int>(explosion->position.y),
                            explosion->width, explosion->height};
        SDL_RenderCopy(game.getRender(), explosion->texture, &srcRect, &dstRect);
    }
}

void SceneMain::updateItems(float deltaTime)
{
    SDL_Rect playerRect;
    if (player.isAlive)
    {
        playerRect = {static_cast<int>(player.position.x), static_cast<int>(player.position.y), player.width,
                      player.height};
    }

    for (auto it = itemList.begin(); it != itemList.end();)
    {
        Item *item = *it;
        // 更新物品的位置
        item->position.x = item->position.x + deltaTime * item->speed * item->direction.x;
        item->position.y = item->position.y + deltaTime * item->speed * item->direction.y;
        // 判断是否碰撞到屏幕边缘而反弹
        if (item->bounceCount > 0)
        {
            if (item->position.x <= 0 || item->position.x + item->width >= game.getWindowWidth())
            {
                item->direction.x = -item->direction.x;
                item->bounceCount--;
            }
            if (item->position.y <= 0 || item->position.y + item->height >= game.getWindowHeight())
            {
                item->direction.y = -item->direction.y;
                item->bounceCount--;
            }
        }
        else if (outOfWindow(&item->position, item->width, item->height))
        {
            // 超出屏幕则删除
            delete item;
            it = itemList.erase(it);
            continue;
        }
        // 物品和玩家碰撞
        SDL_Rect itemRect = {static_cast<int>(item->position.x), static_cast<int>(item->position.y), item->width,
                             item->height};
        if (player.isAlive && SDL_HasIntersection(&playerRect, &itemRect))
        {
            // 玩家获得物品
            getItem(item);
            delete item;
            it = itemList.erase(it);
            continue;
        }
        ++it;
    }
}

bool SceneMain::outOfWindow(const SDL_FPoint *position, int width, int height)
{
    return position->x < -width || position->x >= game.getWindowWidth() + width || position->y < -height ||
           position->y >= game.getWindowHeight() + height;
}

void SceneMain::renderItems()
{
    for (auto &item : itemList)
    {
        SDL_Rect imgRect = {static_cast<int>(item->position.x), static_cast<int>(item->position.y), item->width,
                            item->height};
        SDL_RenderCopy(game.getRender(), item->texture, nullptr, &imgRect);
    }
}

void SceneMain::getItem(const Item *item)
{
    if (!player.isAlive)
    {
        return;
    }
    if (item->type == ItemType::Life)
    {
        player.currentHealth += 1;
        if (player.currentHealth > player.maxHealth)
        {
            player.currentHealth = player.maxHealth;
        }
    }
    Mix_PlayChannel(-1, chuckMap[PLAYER_GET_ITEM_CHUCK], 0);
    score += 5;
}

void SceneMain::renderUI()
{
    int x = 10, y = 10;
    int width = 30;
    int offset = 5;
    SDL_SetTextureAlphaMod(healthTexture, 100);
    for (int i = 0; i < player.maxHealth; i++)
    {
        SDL_Rect dst = {x + i * (width + offset), y, width, width};
        SDL_RenderCopy(game.getRender(), healthTexture, nullptr, &dst);
    }
    SDL_SetTextureAlphaMod(healthTexture, 255);

    for (int i = 0; i < player.currentHealth; i++)
    {
        SDL_Rect dst = {x + i * (width + offset), y, width, width};
        SDL_RenderCopy(game.getRender(), healthTexture, nullptr, &dst);
    }
    SDL_Color textColor = {255, 255, 255, 255};
    SDL_Surface *scoreSurface = TTF_RenderUTF8_Solid(scoreFont, ("SCORE: " + std::to_string(score)).c_str(), textColor);
    SDL_Texture *scoreTexture = SDL_CreateTextureFromSurface(game.getRender(), scoreSurface);

    // 绘制文本
    SDL_Rect scoreRect = {game.getWindowWidth() - scoreSurface->w - 10, 10, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(game.getRender(), scoreTexture, nullptr, &scoreRect);

    if (gameTipTimer <= 3.0f && blinkTimer <= 0.5f) {
        game.renderTextByRate(scoreFont, "按J射击", 0.5f, 0.5f);
    }
    // 清理资源
    SDL_DestroyTexture(scoreTexture);
    SDL_FreeSurface(scoreSurface);
}
