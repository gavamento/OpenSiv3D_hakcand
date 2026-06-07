#pragma once

#include "GameOBj.h"
#include <string>

class Player;

class Enemy : public GameOBJ {
private:
  Player *m_player;
  double m_speed = 100.0;        // 移動速度
  Stopwatch m_attackTimer;       // 攻撃タイマー
  double m_attackInterval = 2.0; // 攻撃間隔（秒）
  double m_attackRange = 25.0;   // 攻撃範囲
  int m_hp = 50;                 // HP
  const Texture emoji2{U"🐕"_emoji};

public:
  Enemy(GameWorld *owner, const Vec2 &position, Player *player);

  // 更新（更新時間）
  void updete(double deltaTime) override;

  // 描画
  void draw() const override;

  // ダメージ
  void Damage(int damage) override;
};
