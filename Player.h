#pragma once

#include "GameOBj.h"
#include "Weapon.h"
#include <functional>
#include <memory>
#include <vector>

class Player : public GameOBJ {
private:
  int m_type;
  double m_speed = 200.0; // 移動速度

  // ステータス
  int m_hp = 100;
  int m_maxHP = 100;
  int m_xp = 0;
  int m_maxXP = 10;
  int m_level = 1;
  int m_score = 0; // スコア

  // 武器システム
  std::vector<std::unique_ptr<Weapon>> m_weapons;

public:
  const Texture emoji1{U"🧙"_emoji};

  Player(GameWorld *owner, const Vec2 &position);

  // 更新（更新時間）
  void updete(double deltaTime) override;

  // 描画
  void draw() const override;

  // ダメージ
  void Damage(int damage) override;

  // 回復
  void Heal(int amount);

  // 経験値追加
  void AddXP(int xp);
  void CheckLevelUp();

  // スコア
  void AddScore(int score) { m_score += score; }
  int GetScore() const { return m_score; }

  // レベルアップメニュー関係
  bool m_showLevelUpMenu = false;
  bool IsLevelUpMenuOpen() const { return m_showLevelUpMenu; }
  void CloseLevelUpMenu() { m_showLevelUpMenu = false; }

  // 強化オプション
  struct UpgradeOption {
    String name;
    String desc;
    std::function<void()> action;
  };
  std::vector<UpgradeOption> m_currentUpgradeOptions;
  void GenerateUpgradeOptions();
  void ApplyUpgrade(int index);

  // Helper to add weapon
  void AddWeapon(WeaponType type);

  // インベントリ
  struct InventoryItem {
    int type;
    int level = 1;
  };
  std::vector<InventoryItem> m_inventory;
  bool m_showInventory = false;
  bool IsInventoryOpen() const { return m_showInventory; }
  void ToggleInventory() { m_showInventory = !m_showInventory; }
  void CollectItem(int type);
  void UseItem(int index);
  void UpdateInventory(); // インベントリの更新（入力処理）
  void DrawInventory();   // インベントリの描画とUI操作

  // ガチャ＆合成システム
  int m_dragItemIndex = -1;
  int m_selectedItemIndex = -1;      // 選択中のアイテムインデックス
  int m_itemBonus[4] = {0, 0, 0, 0}; // 各アイテムタイプの効果ボーナス
  void GachaItem();
  void MergeItems(int indexA, int indexB);
  void SacrificeItem(int index); // アイテムを犠牲にして効果を強化

  // インベントリ拡張機能
  int m_filterType = -1; // -1: All, 0: Consumable, 1: Equipment
  bool m_sortAscending = true;
  void SortInventory();

  struct ItemInfo {
    String name;
    String desc;
    Texture icon; // Cache key or copy? Better just redraw or use the static map
                  // in cpp
  };
  ItemInfo GetItemInfo(int type, int level = 1) const;
};
