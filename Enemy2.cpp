#include "Enemy2.h"
#include "Attak.h"
#include "GameWorld.h"
#include "Player.h"
#include "stdafx.h"
#include "xp.h"


Enemy2::Enemy2(GameWorld *owner, const Vec2 &position, Player *player)
    : GameOBJ(owner, "Enemy2"), m_player(player) {
  SetPosition(position);
  m_attackTimer.start();
}

void Enemy2::updete(double deltaTime) {
  // プレイヤーを最新の状態で取得（削除された可能性があるため）
  if (GetOwner()) {
    auto players = GetOwner()->GetGameObjects("Player");
    if (players.empty()) {
      // プレイヤーが見つからない場合は待機（削除しない）
      return;
    }
    Player *newPlayer = dynamic_cast<Player *>(players[0]);
    if (newPlayer && !newPlayer->IsDestroy()) {
      m_player = newPlayer;
    }
  }

  if (!m_player || m_player->IsDestroy()) {
    // プレイヤーが存在しない場合は待機（削除しない）
    return;
  }

  // プレイヤーへの方向ベクトル
  Vec2 direction = m_player->GetPosition() - GetPosition();
  double distance = direction.length();

  // 距離が0の場合は処理をスキップ
  if (distance < 0.001) {
    return;
  }

  Vec2 velocity = Vec2(0, 0);

  // 攻撃範囲内にいるかチェック
  if (distance <= m_attackRange) {
    // 攻撃範囲内にいる場合はプレイヤーの位置まで移動（重なるように）
    if (distance > 0.0) {
      velocity = direction.normalized() * m_speed * deltaTime;
      // プレイヤーの位置を超えないように制限
      if (velocity.length() > distance) {
        velocity = direction.normalized() * distance;
      }
    }

    // 攻撃 (接触ダメージ)
    if (m_attackTimer.sF() >= m_attackInterval) {
      if (m_player) {
        m_player->Damage(20); // 接触ダメージ: 20 (Stronger)
      }
      m_attackTimer.restart();
    }
  } else {
    // プレイヤーに向かって移動
    if (distance > 0.0) {
      velocity = direction.normalized() * m_speed * deltaTime;
    }
  }

  // --- 重なり防止 (Separation) ---
  Vec2 separation(0, 0);
  int neighborCount = 0;
  double separationRadius = 30.0; // 分離する距離

  auto applySeparation = [&](const std::string &tag) {
    auto neighbors = GetOwner()->GetGameObjects(tag);
    for (auto neighbor : neighbors) {
      if (neighbor == this || neighbor->IsDestroy())
        continue;

      double d = GetPosition().distanceFrom(neighbor->GetPosition());
      if (d < separationRadius && d > 0.001) {
        Vec2 away = (GetPosition() - neighbor->GetPosition()).normalized();
        separation += away / d; // 距離が近いほど強く反発
        neighborCount++;
      }
    }
  };

  applySeparation("Enemy");
  applySeparation("Enemy2");

  if (neighborCount > 0) {
    // 分離力を速度に加算
    velocity += separation * 500.0 * deltaTime;
  }
  // -----------------------------

  SetPosition(GetPosition() + velocity);

  // プレイヤーの攻撃オブジェクトとの当たり判定（エネミー自身が生成した攻撃は除外）
  auto attacks = GetOwner()->GetGameObjects("Attack");
  for (auto *attackObj : attacks) {
    if (attackObj && !attackObj->IsDestroy()) {
      // Attackクラスにキャスト
      Attack *attack = dynamic_cast<Attack *>(attackObj);
      if (attack) {
        // プレイヤーが生成した攻撃のみチェック
        if (attack->GetAttackerTag() == "Player") {
          double attackDistance =
              (attack->GetPosition() - GetPosition()).length();
          if (attackDistance <= 15.0) // 攻撃範囲
          {
            // ダメージを受ける
            Damage(attack->m_damage);
            attack->Destroy(); // 攻撃は1回だけ有効
            break;             // 1回の攻撃で1回だけダメージ
          }
        }
      }
    }
  }
}

void Enemy2::Damage(int damage) {
  m_hp -= damage;
  if (m_hp <= 0) {
    // 経験値をドロップ
    GetOwner()->RegisterGameObject(
        std::make_unique<XP>(GetOwner(), GetPosition()));

    // Score
    if (m_player)
      m_player->AddScore(10);

    Destroy();
  }
}

void Enemy2::draw() const {
  // エネミー2の描画（カニ）
  emoji3.scaled(0.25).drawAt(GetPosition());

  // 攻撃範囲の表示（デバッグ用）
  // if (m_player && !m_player->IsDestroy())
  //{
  //	double distance = (m_player->GetPosition() - GetPosition()).length();
  //	if (distance <= m_attackRange)
  //	{
  //		Circle(GetPosition(), m_attackRange).drawFrame(1,
  // Palette::Pink);
  //	}
  //}
}
