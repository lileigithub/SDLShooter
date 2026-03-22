#pragma once

#include <SDL.h>
#include <SDL_mixer.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include <list>
#include <map>
#include <random>
#include <string>
#include <thread>

#include "Object.h"
#include "Scene.h"

class SceneMain : public Scene {
 public:
  const std::string PLAYER_SHOOT_CHUCK = "PLAYER_SHOOT_CHUCK";
  const std::string ENEMY_SHOOT_CHUCK = "ENEMY_SHOOT_CHUCK";
  const std::string PLAYER_EXPLOSION_CHUCK = "PLAYER_EXPLOSION_CHUCK";
  const std::string ENEMY_EXPLOSION_CHUCK = "ENEMY_EXPLOSION_CHUCK";
  const std::string PLAYER_GET_ITEM_CHUCK = "PLAYER_GET_ITEM_CHUCK";
  const std::string HITED_CHUCK = "HITED_CHUCK";  // 受击音效
  SceneMain();
  ~SceneMain();
  
  void init() override;
  void handleEvents(SDL_Event* event) override;
  void update(float deltaTime) override;
  void render() override;
  void clean() override;


  void updateBulletsOfPlayer(float deltaTime);
  void updateEnemies(float deltaTime);
  void updateBulletsOfEnemy(float deltaTime);
  void updatePlayer();
  void updateExplosions(float deltaTime);
  void updateItems(float deltaTime);

  void renderBulletsOfPlayer();
  void renderEnemies();
  void renderBulletsOfEnemy();
  void renderExplosions();
  void renderItems();
  void renderUI();
  
  void keyboardControl(float deltaTime);
  void shootByPlayer();
  void shootByEnemy(Enemy* enemy);
  void spawnEnemy();
  void destroyEnemy(Enemy* enemy);
  void createItem(const SDL_FPoint* position);
  void explosionAt(const SDL_FPoint* position, int width, int height);
  bool outOfWindow(const SDL_FPoint* position, int width, int height);
  void getItem(const Item* item);

 private:
  // 音频和字体资源结构体 - 用于异步释放（这些操作较慢）
  struct AudioAndFontResources {
    Mix_Music* bgm = nullptr;
    std::map<std::string, Mix_Chunk*> chuckMap;
    TTF_Font* scoreFont = nullptr;
  };

  // 异步释放音频和字体
  static void cleanAudioAndFontAsync(AudioAndFontResources resources);

  Player player;

  std::mt19937 gen;
  std::uniform_real_distribution<float> dis;

  // 玩家子弹模板
  BulletOfPlayer bulletOfPlayerTemplate;
  // 玩家子弹列表
  std::list<BulletOfPlayer*> bulletListOfPlayer;

  // 敌人模板
  Enemy enemyTemplate;
  // 敌人列表
  std::list<Enemy*> enemyList;
  // 敌人子弹模板
  BulletOfEnemy bulletOfEnemyTemplate;
  // 敌人子弹列表
  std::list<BulletOfEnemy*> bulletListOfEnemy;

  // 爆炸特效模板
  Explosion explosionTemplate;
  // 爆炸特效列表
  std::list<Explosion*> explosionList;

  // 生命道具模板
  Item itemLifeTemplate;
  // 道具列表
  std::list<Item*> itemList;

  // 背景音乐
  Mix_Music* bgm;
  // 音效
  std::map<std::string, Mix_Chunk*> chuckMap;
  // 血量UI
  SDL_Texture* healthTexture;
  // 玩家得分数
  int score = 0;
  // 得分文字
  TTF_Font* scoreFont;
  
  // 延时进入endScene
  float toEndTimer = 0.0f;
  // 游戏提示
  float gameTipTimer = 0.0f;
  // 闪烁计时
  float blinkTimer = 0.0f;
};