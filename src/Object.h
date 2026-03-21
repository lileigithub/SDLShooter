#pragma once

#include "SDL.h"
enum class ItemType {
  Life,    // 生命可以增加玩家的当前生命值，最多不超过最大生命值
  Shield,  // 盾牌可以吸收一次敌人子弹的伤害
  Time     // 时间可以暂时减缓敌人和敌人子弹的移动速度，持续5秒
};

struct Player {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 300;             // 每秒移动的像素数
  Uint32 lastShootTime = 0;    // 上次射击的时间戳
  Uint32 shootCooldown = 200;  // 射击冷却时间，单位为毫秒
  int currentHealth = 3;       // 当前生命值
  int maxHealth = 3;           // 最大生命值
  bool isAlive = true;         // 是否存活
};

struct BulletOfPlayer {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 800;  // 每秒移动的像素数
  int damage = 1;   // 伤害值
};

struct Enemy {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 150;              // 每秒移动的像素数
  Uint32 lastShootTime = 0;     // 上次射击的时间戳
  Uint32 shootCooldown = 2000;  // 射击冷却时间，单位为毫秒
  int currentHealth = 2;        // 当前生命值
};

struct BulletOfEnemy {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 400;                // 每秒移动的像素数
  SDL_FPoint direction = {0, 1};  // 默认向下移动
  int damage = 1;                 // 伤害值
};

struct Explosion {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  Uint32 startTime = 0;  // 爆炸开始时间戳
  int FPS = 10;          // 爆炸动画帧数
  int currentFrame = 0;  // 当前动画帧
  int totalFrames;       // 总帧数
};

struct Item {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 150;
  ItemType type = ItemType::Life;
  int bounceCount = 3;  // 反弹次数
  SDL_FPoint direction = {0, 0};
};

struct Background {
  SDL_Texture* texture;
  SDL_FPoint position = {0, 0};
  int width;
  int height;
  int speed = 20;
  float offset = 0;
};
