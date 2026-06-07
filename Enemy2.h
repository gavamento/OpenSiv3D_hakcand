#pragma once

#include "GameOBj.h"

class Player;

class Enemy2 : public GameOBJ {
private:
  Player *m_player;
  double m_speed = 112.5;        // 移動速度（通常のエネミーより速い -> 75%）
  Stopwatch m_attackTimer;       // 攻撃タイマー
  double m_attackInterval = 1.5; // 攻撃間隔（秒）（通常のエネミーより短い）
  double m_attackRange = 30.0;   // 攻撃範囲（通常のエネミーより広い）
  int m_hp = 100;                // HP
  const Texture emoji3{U"🕷️"_emoji}; // カニ(大嘘)の絵文字
public:
  Enemy2(GameWorld *owner, const Vec2 &position, Player *player);

  // 更新（更新時間）
  void updete(double deltaTime) override;

  // 描画
  void draw() const override;

  // ダメージ
  void Damage(int damage) override;
};
