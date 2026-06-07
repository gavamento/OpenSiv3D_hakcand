#include "xp.h"
#include "GameWorld.h"
#include "Player.h"
#include "stdafx.h"

XP::XP(GameWorld *owner, const Vec2 &position) : GameOBJ(owner, "XP") {
  SetPosition(position);
}

XP::~XP() {}

void XP::updete(double deltaTime) {
  // プレイヤーとの衝突判定
  auto players = GetOwner()->GetGameObjects("Player");
  for (auto player : players) {
    double distance = player->GetPosition().distanceFrom(GetPosition());

    // Magnet Effect: Move towards player if within range (e.g., 150.0)
    // Player speed is approx 200.0, so 1.5x is 300.0
    if (distance < 150.0) {
      Vec2 dir = (player->GetPosition() - GetPosition()).normalized();
      SetPosition(GetPosition() + dir * 300.0 * deltaTime);

      // Recalculate distance after movement for collection check
      distance = player->GetPosition().distanceFrom(GetPosition());
    }

    // 距離をチェック (25.0ピクセル以内なら取得)
    if (distance < 25.0) {
      // プレイヤーに経験値を加算
      Player *p = dynamic_cast<Player *>(player);
      if (p) {
        p->AddXP(1); // 1XP獲得
      }

      // 削除する
      Destroy();
      break;
    }
  }
}
void XP::draw() const { xpemoji1.scaled(0.25).drawAt(GetPosition()); }
