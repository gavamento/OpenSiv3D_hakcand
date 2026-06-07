#include "Item.h"
#include "GameWorld.h"
#include "Player.h"
#include "stdafx.h"

Item::Item(GameWorld *owner, const Vec2 &position, int type)
    : GameOBJ(owner, "Item"), m_type(type) {
  SetPosition(position);
}

void Item::updete(double deltaTime) {
  // アイテム生成処理（必要ならコメント解除して使用）
  // if (m_ItemCooldown.sF() >= 10) {
  //	int ItemPosX = (Random<int>(10) * 10);
  //	int ItemPosY = (Random<int>(10) * 10);
  //	GetOwner()->RegisterGameObject(std::make_unique<Item>(GetOwner(), Vec2{
  // ItemPosX, ItemPosY })); 	m_ItemCooldown.restart();
  //}

  // プレイヤーとのあたり判定
  // プレイヤーの取得
  auto players = GetOwner()->GetGameObjects("Player");

  for (auto playerObj : players) {
    // 距離をチェック (25.0ピクセル以内なら取得とみなす)
    if (playerObj->GetPosition().distanceFrom(GetPosition()) < 25.0) {
      // Playerクラスにキャストして効果処理を実行
      if (auto player = dynamic_cast<Player *>(playerObj)) {
        player->CollectItem(m_type);
      }

      // アイテムを削除
      Destroy();
      break;
    }
  }
}

void Item::draw() const {
  // ITEMLISTのインスタンスをstaticで生成 (テクスチャ読み込みを一回にするため)
  static const ITEMLIST items;

  switch (m_type) {
  case 0:
    items.Hele.scaled(0.5).drawAt(GetPosition());
    break;
  case 1:
    items.box.scaled(0.5).drawAt(GetPosition());
    break;
  case 2:
    items.wepon.scaled(0.5).drawAt(GetPosition());
    break;
  case 3:
    items.item4.scaled(0.5).drawAt(GetPosition());
    break;
  default:
    items.Hele.scaled(0.5).drawAt(GetPosition());
    break;
  }
}
