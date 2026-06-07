#include "Weapon.h"
#include "Attak.h"
#include "GameWorld.h"
#include "stdafx.h"


// Base Weapon Implementation
Weapon::Weapon(GameWorld *owner, const Vec2 &position, WeaponType type)
    : GameOBJ(owner, "Weapon"), m_type(type) {
  SetPosition(position);
  m_cooldown.start();
}

void Weapon::updete(double deltaTime) {
  // Auto-fire logic: Check cooldown
  if (m_cooldown.sF() >= m_baseCooldownTime) {
    Fire();
    m_cooldown.restart();
  }
}

void Weapon::draw() const {
  // Base draw does nothing usually, subclasses handle it
}

void Weapon::LevelUp() {
  m_level++;
  // Specific scaling
  switch (m_type) {
  case WeaponType::Sword:
    m_damage += 5;
    break;
  case WeaponType::Bow:
    m_damage += 3;
    break;
  case WeaponType::Magic:
    m_damage += 3;
    break;
  case WeaponType::Axe:
    m_damage += 5;
    break;
  case WeaponType::HolyAura:
    m_damage += 2;
    break;
  case WeaponType::Lightning:
    m_damage += 10;
    break;
  default:
    m_damage += 5;
    break;
  }
  if (m_level % 3 == 0)
    m_projectileCount++;
  m_baseCooldownTime = Max(0.1, m_baseCooldownTime * 0.9);
}

void Weapon::DecreaseCooldown(double amount) {
  m_baseCooldownTime = Max(0.05, m_baseCooldownTime - amount);
}

void Weapon::IncreaseProjectileCount(int amount) {
  m_projectileCount += amount;
}

// Sword Implementation
Sword::Sword(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::Sword) {
  m_name = U"剣";
  m_desc = U"近くの敵を切り裂く";
  m_baseCooldownTime = 1.0;
  m_damage = 20;
}

void Sword::Fire() {
  // Spawn simple attack frame or hitbox
  // Sword usually has a visual swing.
  // Logic: Closest enemy or Mouse direction?
  // User used Mouse Direction in Player.cpp. We will stick to Mouse Direction
  // for now.

  m_isFiring = true;
  m_animTimer.restart();

  // Actual Hitbox creation (Invisible or uses visual?)
  // In Player.cpp, "Attack" object was created.
  Vec2 dir = (Cursor::Pos() - GetPosition()).normalized();
  if (dir.isZero())
    dir = Vec2(1, 0);

  Vec2 attackPos = GetPosition() + dir * 15.0;
  // Damage: 20
  auto attack = std::make_unique<Attack>(GetOwner(), attackPos, "Player",
                                         Vec2{0, 0}, U" ", false, m_damage);
  GetOwner()->RegisterGameObject(std::move(attack));
}

void Sword::draw() const {
  // Draw Swing Animation if firing
  if (m_isFiring && m_animTimer.sF() < 0.3) {
    static const Texture swordTex(U"⚔️"_emoji); // Cache texture

    // Visuals similar to Player.cpp
    Vec2 pos = GetPosition();
    Vec2 dir = (Cursor::Pos() - pos).normalized();
    if (dir.isZero())
      dir = Vec2(1, 0);

    double angle = Atan2(dir.y, dir.x);
    double animProgress = m_animTimer.sF() / 0.3;
    double swingAngle = angle + (animProgress - 0.5) * 2.0;

    Vec2 swordPos = pos + Vec2(cos(swingAngle), sin(swingAngle)) * 12.5;
    swordTex.scaled(0.25).rotated(swingAngle).drawAt(swordPos);
  } else if (m_isFiring && m_animTimer.sF() >= 0.3) {
    // End logic handled in update usually
  }
}

// Bow Implementation
Bow::Bow(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::Bow) {
  m_name = U"弓";
  m_desc = U"遠くの敵を射抜く";
  m_baseCooldownTime = 0.8;
  m_damage = 15;
}

void Bow::Fire() {
  Vec2 dir = (Cursor::Pos() - GetPosition()).normalized();
  if (dir.isZero())
    dir = Vec2(1, 0);

  for (int i = 0; i < m_projectileCount; ++i) {
    double angleOffset =
        (i - (m_projectileCount - 1) / 2.0) * 15.0 * (3.14159 / 180.0);
    Vec2 shotDir = dir.rotated(angleOffset);

    // Bow projectile
    // Damage: 70
    auto attack = std::make_unique<Attack>(
        GetOwner(), GetPosition() + shotDir * 10.0, "Player", shotDir * 600.0,
        U"🧿", false, m_damage);
    GetOwner()->RegisterGameObject(std::move(attack));
  }
}

// Magic Implementation
Magic::Magic(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::Magic) {
  m_name = U"魔法";
  m_desc = U"誘導弾を放つ";
  m_baseCooldownTime = 1.5;
  m_damage = 30;
}

void Magic::Fire() {
  // Find nearest enemy
  auto enemies1 = GetOwner()->GetGameObjects("Enemy");
  auto enemies2 = GetOwner()->GetGameObjects("Enemy2");

  GameOBJ *nearest = nullptr;
  double minDst = 1000000.0; // Large value

  auto checkEnemy = [&](GameOBJ *e) {
    if (!e)
      return;
    double d = GetPosition().distanceFrom(e->GetPosition());
    if (d < minDst) {
      minDst = d;
      nearest = e;
    }
  };

  for (auto e : enemies1)
    checkEnemy(e);
  for (auto e : enemies2)
    checkEnemy(e);

  for (int i = 0; i < m_projectileCount; ++i) {
    Vec2 dir;
    if (nearest) {
      // Target the nearest enemy
      dir = (nearest->GetPosition() - GetPosition()).normalized();

      // Add slight spread if multiple projectiles
      if (m_projectileCount > 1) {
        double angle = Atan2(dir.y, dir.x);
        double spread = 15.0 * (3.14159 / 180.0);
        double offset = (i - (m_projectileCount - 1) / 2.0) * spread;
        dir = Vec2(cos(angle + offset), sin(angle + offset));
      }
    } else {
      // Fallback: Random direction
      double angle = Random(0.0, 360.0) * (3.14159 / 180.0);
      dir = Vec2(cos(angle), sin(angle));
    }

    // Magic Damage: 30
    auto attack = std::make_unique<Attack>(GetOwner(), GetPosition(), "Player",
                                           dir * 200.0, U"🔥", false, m_damage);
    GetOwner()->RegisterGameObject(std::move(attack));
  }
}

// Axe Implementation
Axe::Axe(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::Axe) {
  m_name = U"斧";
  m_desc = U"上空へ投げる";
  m_baseCooldownTime = 1.2;
  m_damage = 25; // Damage 25
}

void Axe::Fire() {
  // Parabolic arc simulation (simple high Y velocity that falls?)
  // Attack class implementation in Attak.cpp might need gravity support.
  // For now, simple upward shot that falls?
  for (int i = 0; i < m_projectileCount; ++i) {
    Vec2 dir(Random(-0.5, 0.5), -1.0); // Upish
    auto attack = std::make_unique<Attack>(GetOwner(), GetPosition(), "Player",
                                           dir.normalized() * 500.0, U"🪓",
                                           true, m_damage);
    GetOwner()->RegisterGameObject(std::move(attack));
  }
}

// HolyAura Implementation
HolyAura::HolyAura(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::HolyAura) {
  m_name = U"聖なるオーラ";
  m_desc = U"敵を寄せ付けない";
  m_baseCooldownTime = 2.0;
  m_damage = 8;
  m_isActive = false;
  m_auraDuration = 4.0;
  m_pulseInterval = 0.5;
}

void HolyAura::Fire() {
  m_isActive = true;
  m_durationTimer.restart();
  m_pulseTimer.restart();
  // Immediate pulse on activation? Yes.
  // But update() will handle initial pulse if timer > interval?
  // Let's force timer to overflow to trigger immediate pulse.
  // Actually, easiest is just let update handle it if we set timer to large
  // value? No, just let logic flow. Or force one pulse now.
  auto attack =
      std::make_unique<Attack>(GetOwner(), GetPosition(), "Player", Vec2{0, 0},
                               U"HIDDEN", false, m_damage, 0.1);
  attack->m_radius = 100.0f;
  GetOwner()->RegisterGameObject(std::move(attack));
}

void HolyAura::updete(double deltaTime) {
  Weapon::updete(deltaTime); // Base cooldown logic

  if (m_isActive) {
    // 寿命チェック
    if (m_durationTimer.sF() >= m_auraDuration) {
      m_isActive = false;
    }

    // パルス発生チェック
    if (m_pulseTimer.sF() >= m_pulseInterval) {
      m_pulseTimer.restart();

      // Pulse Attack
      // Visual is handled by draw() separately.
      // This is an invisible hitbox.
      auto attack =
          std::make_unique<Attack>(GetOwner(), GetPosition(), "Player",
                                   Vec2{0, 0}, U"HIDDEN", false, m_damage, 0.1);
      attack->m_radius = 100.0f; // Large radius
      GetOwner()->RegisterGameObject(std::move(attack));
    }
  }
}

void HolyAura::draw() const {
  if (m_isActive) {
    // Semi-transparent circle
    Circle(GetPosition(), 100).draw(ColorF(1.0, 1.0, 0.0, 0.3));
    Circle(GetPosition(), 100).drawFrame(2, Palette::Gold);
  }
}

// Lightning Implementation
Lightning::Lightning(GameWorld *owner, const Vec2 &pos)
    : Weapon(owner, pos, WeaponType::Lightning) {
  m_name = U"雷";
  m_desc = U"敵に雷を落とす";
  m_baseCooldownTime = 2.5;
  m_damage = 50;
}

void Lightning::Fire() {
  // Find random enemy
  auto enemies1 = GetOwner()->GetGameObjects("Enemy");
  auto enemies2 = GetOwner()->GetGameObjects("Enemy2");

  std::vector<GameOBJ *> targets;
  for (auto e : enemies1)
    targets.push_back(e);
  for (auto e : enemies2)
    targets.push_back(e);

  if (targets.empty())
    return;

  // Strike random targets based on projectile count
  for (int i = 0; i < m_projectileCount; ++i) {
    GameOBJ *target = targets[Random(0, (int)targets.size() - 1)];

    // Spawn lightning at target position
    // 1. Hitbox (Invisible, High Damage, Short life)
    auto hitbox =
        std::make_unique<Attack>(GetOwner(), target->GetPosition(), "Player",
                                 Vec2{0, 0}, U"HIDDEN", false, m_damage, 0.1);
    GetOwner()->RegisterGameObject(std::move(hitbox));

    // 2. Visual (Visible, No Damage, Long life)
    auto visual =
        std::make_unique<Attack>(GetOwner(), target->GetPosition(), "Player",
                                 Vec2{0, 0}, U"⚡", false, 0, 0.5);
    GetOwner()->RegisterGameObject(std::move(visual));
  }
}
