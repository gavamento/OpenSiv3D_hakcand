#include "Attak.h"
#include "GameWorld.h"
#include "stdafx.h"
#include <map>


Attack::Attack(GameWorld *owner, const Vec2 &position,
               const std::string &attackerTag, const Vec2 &velocity,
               const String &emoji, bool hasGravity, int damage,
               double lifetime)
    : GameOBJ(owner, "Attack"), m_type(0), m_attackerTag(attackerTag),
      m_velocity(velocity), m_emoji(emoji), m_hasGravity(hasGravity),
      m_damage(damage), m_lifetime(lifetime) {
  SetPosition(position);
  m_activeTime.start(); // タイマーを開始
}

void Attack::updete(double deltaTime) {
  // Apply Gravity
  if (m_hasGravity) {
    m_velocity.y += 980.0 * deltaTime;
  }

  // 移動処理
  if (!m_velocity.isZero()) {
    SetPosition(GetPosition() + m_velocity * deltaTime);
  }

  // 寿命
  if (m_activeTime.sF() >= m_lifetime) {
    Destroy();
  }
}

void Attack::draw() const {
  // 速度がある場合は弾を描画
  // 速度がある場合、またはEmojiが設定されている場合は描画
  if (!m_velocity.isZero() || (m_emoji != U" " && !m_emoji.isEmpty())) {
    // 進行方向に回転させて描画
    double angle = 0.0;
    if (!m_velocity.isZero()) {
      angle = Atan2(m_velocity.y, m_velocity.x);
    }

    if (m_hasGravity)
      angle += Scene::Time() * 10.0; // Spin!

    // Cache textures to avoid W100 and ensure visibility (Texture vs FontAsset)
    // Map emoji string to Texture
    static std::map<String, Texture> emojiTextures;

    String e = m_emoji;

    // Support invisible attacks
    if (e == U"HIDDEN")
      return;

    if (e.isEmpty() || e == U" ")
      e = U"🔥";

    if (emojiTextures.find(e) == emojiTextures.end()) {
      emojiTextures[e] = Texture(Emoji(e));
    }

    // Stationary attacks (Aura/Lightning) should be bigger
    double size = m_velocity.isZero() ? 50.0 : 20.0;
    emojiTextures[e].resized(size).rotated(angle).drawAt(GetPosition());

  } else {
    // 近接攻撃（不可視）のデバッグ描画（必要なら）
    // Circle(GetPosition(), RANGE).drawFrame(2, Palette::Orange);
  }
}
