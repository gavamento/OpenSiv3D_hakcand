#pragma once
#include "GameOBj.h"
#include <Siv3D.hpp>
#include <string>

class Attack : public GameOBJ {
private:
  int m_type;
  static constexpr float RANGE = 32.0f;
  Stopwatch m_activeTime;
  std::string m_attackerTag; // 攻撃を生成したオブジェクトのタグ
  Vec2 m_velocity{0, 0};

public:
  Attack(GameWorld *owner, const Vec2 &position, const std::string &attackerTag,
         const Vec2 &velocity = Vec2{0, 0}, const String &emoji = U"🔥",
         bool hasGravity = false, int damage = 10, double lifetime = 1.5);

  String m_emoji;         // Added member to store visual
  bool m_hasGravity;      // Gravity flag
  int m_damage;           // Damage value
  double m_lifetime;      // Lifetime in seconds
  float m_radius = 15.0f; // Collision radius

  // 更新（更新時間）
  void updete(double deltaTime) override;

  // 描画
  void draw() const override;

  // 攻撃者のタグを取得
  const std::string &GetAttackerTag() const { return m_attackerTag; }
};
