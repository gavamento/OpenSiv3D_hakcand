#pragma once
#include "GameOBj.h"
#include <Siv3D.hpp>
#include <functional>

enum class WeaponType { Sword, Bow, Magic, Axe, HolyAura, Lightning };

class Weapon : public GameOBJ {
protected:
  WeaponType m_type;
  int m_level = 1;
  String m_name;
  String m_desc;

  // Cooldown management
  Stopwatch m_cooldown;
  double m_baseCooldownTime = 1.0;

  // Weapon stats
  int m_damage = 10;
  int m_projectileCount = 1;
  double m_speed = 300.0;
  double m_size = 1.0;

  // Animation / State
  Stopwatch m_animTimer;
  bool m_isFiring = false;

public:
  Weapon(GameWorld *owner, const Vec2 &position, WeaponType type);
  virtual ~Weapon() = default;

  void updete(double deltaTime) override;
  void draw() const override;

  // Level up logic
  void LevelUp();

  // Getters
  int GetLevel() const { return m_level; }
  String GetName() const { return m_name; }
  String GetDesc() const { return m_desc; }
  WeaponType GetType() const { return m_type; }

  String GetStats() const {
    return U"攻撃力: " + Format(m_damage) + U"\n" + U"クールダウン: " +
           Format(m_baseCooldownTime, 2) + U"秒\n" + U"発射数: " +
           Format(m_projectileCount);
  }

  // Stat modifiers
  void DecreaseCooldown(double amount);
  void IncreaseProjectileCount(int amount);

protected:
  virtual void Fire() = 0; // Pure virtual
};

// Subclasses for specific weapon behaviors
class Sword : public Weapon {
public:
  Sword(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
  void draw() const override;
};

class Bow : public Weapon {
public:
  Bow(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
};

class Magic : public Weapon {
public:
  Magic(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
};

class Axe : public Weapon {
public:
  Axe(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
};

class HolyAura : public Weapon {
private:
  bool m_isActive = false;
  Stopwatch m_durationTimer;
  Stopwatch m_pulseTimer;
  double m_auraDuration = 4.0;
  double m_pulseInterval = 0.5;

public:
  HolyAura(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
  void updete(double deltaTime) override; // Override update for pulse logic
  void draw() const override;             // Override draw for visual
};

class Lightning : public Weapon {
public:
  Lightning(GameWorld *owner, const Vec2 &pos);
  void Fire() override;
};
