#include "Player.h"
#include "GameWorld.h"
#include "stdafx.h"


// Note: Item.h might be needed if we refer to Item types explicitly in UseItem
// But UseItem implementation below uses ints.

Player::Player(GameWorld *owner, const Vec2 &position)
    : GameOBJ(owner, "Player"), m_type(0) {
  SetPosition(position);

  // 初期武器: 魔法
  AddWeapon(WeaponType::Magic);
  AddWeapon(WeaponType::HolyAura); // Test: Add HolyAura
}

void Player::updete(double deltaTime) {
  CheckLevelUp(); // 毎フレームレベルアップチェック

  Vec2 velocity(0, 0);

  // WASDキーで移動
  if (KeyW.pressed() || KeyUp.pressed()) {
    velocity.y -= 1.0;
  }
  if (KeyS.pressed() || KeyDown.pressed()) {
    velocity.y += 1.0;
  }
  if (KeyA.pressed() || KeyLeft.pressed()) {
    velocity.x -= 1.0;
  }
  if (KeyD.pressed() || KeyRight.pressed()) {
    velocity.x += 1.0;
  }

  // 正規化して移動
  if (velocity.length() > 0.0) {
    velocity = velocity.normalized() * m_speed * deltaTime;
    SetPosition(GetPosition() + velocity);
  }

  // 画面外に出ないように制限
  Vec2 pos = GetPosition();
  double width = static_cast<double>(Scene::Width());
  double height = static_cast<double>(Scene::Height());
  pos.x = (pos.x < 0.0) ? 0.0 : (pos.x > width) ? width : pos.x;
  pos.y = (pos.y < 0.0) ? 0.0 : (pos.y > height) ? height : pos.y;
  SetPosition(pos);

  // 武器の更新 (位置同期とオート攻撃)
  for (auto &weapon : m_weapons) {
    weapon->SetPosition(pos);
    weapon->updete(deltaTime);
  }

  // インベントリ開閉
  if (KeyB.down()) {
    ToggleInventory();
  }
}

void Player::Damage(int damage) {
  m_hp -= damage;
  if (m_hp <= 0) {
    m_hp = 0;
    // Destroy(); // 死亡処理
  }
}

void Player::Heal(int amount) {
  m_hp += amount;
  if (m_hp > m_maxHP) {
    m_hp = m_maxHP;
  }
}

void Player::AddXP(int xp) {
  m_xp += xp;
  CheckLevelUp();
}

void Player::CheckLevelUp() {
  if (m_xp >= m_maxXP) {
    if (m_showLevelUpMenu)
      return; // 既にメニューが開いている

    m_showLevelUpMenu = true;
    m_level++;
    m_xp -= m_maxXP;
    m_maxXP = static_cast<int>(m_maxXP * 1.2);
    m_maxHP += 10;
    m_hp = m_maxHP; // 全回復

    // 強化選択肢の生成
    GenerateUpgradeOptions();
  }
}

void Player::GenerateUpgradeOptions() {
  m_currentUpgradeOptions.clear();

  std::vector<UpgradeOption> candidates;

  // 1. Existing Weapons (Level Up)
  bool allWeaponsCollected = (m_weapons.size() >= 6); // Assuming 6 types
  for (int i = 0; i < m_weapons.size(); ++i) {
    int idx = i; // capture by value
    candidates.push_back({U"武器強化: " + m_weapons[i]->GetName(),
                          U"Level " + Format(m_weapons[i]->GetLevel()) +
                              U" -> " + Format(m_weapons[i]->GetLevel() + 1),
                          [this, idx]() { m_weapons[idx]->LevelUp(); }});
  }

  // 2. New Weapons (Only if not owned)
  // Check for each type
  WeaponType allTypes[] = {WeaponType::Sword,    WeaponType::Bow,
                           WeaponType::Magic,    WeaponType::Axe,
                           WeaponType::HolyAura, WeaponType::Lightning};
  for (auto t : allTypes) {
    bool owned = false;
    for (const auto &w : m_weapons) {
      if (w->GetType() == t) {
        owned = true;
        break;
      }
    }
    if (!owned) {
      // Create temp weapon to get name/desc? Or hardcode.
      // Hardcoding for simplicity or static getter.
      String name, desc;
      switch (t) {
      case WeaponType::Sword:
        name = U"剣";
        desc = U"近くの敵を切り裂く";
        break;
      case WeaponType::Bow:
        name = U"弓";
        desc = U"遠くの敵を射抜く";
        break;
      case WeaponType::Magic:
        name = U"魔法";
        desc = U"誘導弾を放つ";
        break;
      case WeaponType::Axe:
        name = U"斧";
        desc = U"上空へ投げる";
        break;
      case WeaponType::HolyAura:
        name = U"聖なるオーラ";
        desc = U"敵を寄せ付けない";
        break;
      case WeaponType::Lightning:
        name = U"雷";
        desc = U"敵に雷を落とす";
        break;
      }
      candidates.push_back(
          {U"新武器: " + name, desc, [this, t]() { AddWeapon(t); }});
    }
  }

  // 3. Passives (Always available to fill gaps)
  candidates.push_back({U"最大HPアップ", U"最大HP+20 & 全回復", [this]() {
                          m_maxHP += 20;
                          m_hp = m_maxHP;
                        }});
  candidates.push_back(
      {U"全回復", U"HPを完全に回復する", [this]() { m_hp = m_maxHP; }});
  candidates.push_back(
      {U"経験値ゲット", U"即座に経験値+30", [this]() { AddXP(30); }});

  // Shuffle and pick 3
  // std::shuffle is good but requires <algorithm> and random engine.
  // Using simplified Shuffle with Siv3D Random
  for (int i = 0; i < candidates.size(); ++i) {
    std::swap(candidates[i], candidates[Random(0, (int)candidates.size() - 1)]);
  }

  int pickCount = Min((int)candidates.size(), 3);
  for (int i = 0; i < pickCount; ++i) {
    m_currentUpgradeOptions.push_back(candidates[i]);
  }
}

void Player::ApplyUpgrade(int index) {
  if (index >= 0 && index < m_currentUpgradeOptions.size()) {
    m_currentUpgradeOptions[index].action();
    CloseLevelUpMenu();
    CheckLevelUp(); // 連続レベルアップ対応
  }
}

void Player::AddWeapon(WeaponType type) {
  switch (type) {
  case WeaponType::Sword:
    m_weapons.push_back(std::make_unique<Sword>(GetOwner(), GetPosition()));
    break;
  case WeaponType::Bow:
    m_weapons.push_back(std::make_unique<Bow>(GetOwner(), GetPosition()));
    break;
  case WeaponType::Magic:
    m_weapons.push_back(std::make_unique<Magic>(GetOwner(), GetPosition()));
    break;
  case WeaponType::Axe:
    m_weapons.push_back(std::make_unique<Axe>(GetOwner(), GetPosition()));
    break;
  case WeaponType::HolyAura:
    m_weapons.push_back(std::make_unique<HolyAura>(GetOwner(), GetPosition()));
    break;
  case WeaponType::Lightning:
    m_weapons.push_back(std::make_unique<Lightning>(GetOwner(), GetPosition()));
    break;
  }
}

void Player::draw() const {
  // プレイヤーの描画
  emoji1.scaled(0.25).drawAt(GetPosition());

  // 武器の描画 (剣の軌跡など)
  for (const auto &weapon : m_weapons) {
    weapon->draw();
  }

  // HPバーの描画
  RectF(GetPosition().x - 25, GetPosition().y - 40, 50, 5).draw(Palette::Red);
  RectF(GetPosition().x - 25, GetPosition().y - 40,
        50 * ((double)m_hp / m_maxHP), 5)
      .draw(Palette::Green);

  // XPバーの描画
  RectF(GetPosition().x - 25, GetPosition().y - 35, 50, 3).draw(Palette::Gray);
  RectF(GetPosition().x - 25, GetPosition().y - 35,
        50 * ((double)m_xp / m_maxXP), 3)
      .draw(Palette::Cyan);

  // レベル表示
  FontAsset(U"TitleFont")(U"Lv.", m_level)
      .drawAt(15, GetPosition().x, GetPosition().y - 55, Palette::White);
}

void Player::CollectItem(int type) { m_inventory.push_back({type, 1}); }

void Player::UseItem(int index) {
  if (index < 0 || index >= (int)m_inventory.size())
    return;

  int type = m_inventory[index].type;
  int level = m_inventory[index].level;
  int bonus = (type >= 0 && type < 4) ? m_itemBonus[type] : 0;

  switch (type) {
  case 0:
    Heal((20 + bonus) * level);
    break;
  case 1:
    AddXP((50 + bonus) * level);
    break;
  case 2:
    if (!m_weapons.empty())
      m_weapons[0]->DecreaseCooldown((0.05 + bonus * 0.01) * level);
    break;
  case 3:
    if (!m_weapons.empty())
      m_weapons[0]->IncreaseProjectileCount(level + bonus);
    break;
  default:
    break;
  }
  m_inventory.erase(m_inventory.begin() + index);
}

void Player::SacrificeItem(int index) {
  if (index < 0 || index >= (int)m_inventory.size())
    return;

  int type = m_inventory[index].type;
  int level = m_inventory[index].level;

  if (type >= 0 && type < 4) {
    m_itemBonus[type] += level; // レベル分だけボーナス追加
  }

  m_inventory.erase(m_inventory.begin() + index);
}

Player::ItemInfo Player::GetItemInfo(int type, int level) const {
  static const Texture icon0(U"🌰"_emoji);
  static const Texture icon1(U"📦"_emoji);
  static const Texture icon2(U"🏹"_emoji);
  static const Texture icon3(U"🐕"_emoji);
  static const Texture iconUnknown(U"❓"_emoji);

  ItemInfo info;
  int bonus = (type >= 0 && type < 4) ? m_itemBonus[type] : 0;

  switch (type) {
  case 0:
    info.name = U"薬草";
    info.desc = U"HPを" + Format((20 + bonus) * level) + U"回復する";
    info.icon = icon0;
    break;
  case 1:
    info.name = U"経験値の書";
    info.desc = U"経験値を" + Format((50 + bonus) * level) + U"獲得する";
    info.icon = icon1;
    break;
  case 2:
    info.name = U"研磨石";
    info.desc = U"攻撃速度+" + Format((5 + bonus) * level) + U"%";
    info.icon = icon2;
    break;
  case 3:
    info.name = U"忠犬";
    info.desc = U"発射数+" + Format((1 + bonus) * level);
    info.icon = icon3;
    break;
  default:
    info.name = U"謎の物体";
    info.desc = U"効果不明";
    info.icon = iconUnknown;
    break;
  }
  return info;
}

void Player::SortInventory() {
  if (m_sortAscending)
    std::sort(m_inventory.begin(), m_inventory.end(),
              [](const InventoryItem &a, const InventoryItem &b) {
                if (a.type != b.type)
                  return a.type < b.type;
                return a.level < b.level;
              });
  else
    std::sort(m_inventory.begin(), m_inventory.end(),
              [](const InventoryItem &a, const InventoryItem &b) {
                if (a.type != b.type)
                  return a.type > b.type;
                return a.level > b.level;
              });
  m_sortAscending = !m_sortAscending;
}

void Player::UpdateInventory() {
  if (KeyB.down()) {
    ToggleInventory();
    return;
  }
}

void Player::DrawInventory() {
  if (!m_showInventory)
    return;

  Rect(Scene::Size()).draw(ColorF{0, 0, 0, 0.5});

  Vec2 center = Scene::Center();
  RectF(center.x - 400, center.y - 300, 800, 600)
      .draw(Palette::Brown)
      .drawFrame(2, Palette::Gold);

  FontAsset(U"TitleFont")(U"いんべんとり～").drawAt(center.x, center.y - 250);

  if (SimpleGUI::Button(U"すべて", center + Vec2(-350, -180), 100))
    m_filterType = -1;
  if (SimpleGUI::Button(U"あいてむ", center + Vec2(-230, -180), 120))
    m_filterType = 0;
  if (SimpleGUI::Button(U"そうび", center + Vec2(-90, -180), 100))
    m_filterType = 1;

  if (SimpleGUI::Button(U"そーと", center + Vec2(200, -180), 100))
    SortInventory();

  // Gacha Button
  const int GACHA_COST = 50;
  String gachaLabel = U"ガチャ (" + Format(GACHA_COST) + U"pt)";
  if (m_score < GACHA_COST)
    gachaLabel = U"(スコア不足)";
  if (SimpleGUI::Button(gachaLabel, center + Vec2(310, -180), 160)) {
    GachaItem();
  }

  // Score Display
  FontAsset(U"TitleFont")(U"スコア: " + Format(m_score))
      .draw(center + Vec2(-350, -220), Palette::Yellow);

  struct DisplaySlot {
    bool isWeapon;
    int index;
    int itemType; // Only for items
  };
  std::vector<DisplaySlot> slots;

  // 1. Add Weapons (if All or Equipment)
  if (m_filterType == -1 || m_filterType == 1) {
    for (int i = 0; i < m_weapons.size(); ++i) {
      slots.push_back({true, i, 0});
    }
  }

  // 2. Add Items (if All or Items)
  if (m_filterType == -1 || m_filterType == 0) {
    for (int i = 0; i < m_inventory.size(); ++i) {
      slots.push_back({false, i, m_inventory[i].type});
    }
  }

  // Grid Settings
  int cols = 10;
  double cellSize = 50.0;
  Vec2 startPos = center - Vec2(cols * cellSize / 2.0, 100);

  // Detail Box Variables
  static int selectedWeaponIndex = -1;
  static bool isWeaponSelected = false;

  String dName = U"";
  String dDesc = U"";
  String dStats = U"";

  static const Texture weaponIcons[] = {
      Texture(U"⚔️"_emoji),
      Texture(U"🏹"_emoji),
      Texture(U"🧙"_emoji),
      Texture(U"🪓"_emoji),
      Texture(U"🛡️"_emoji),
      Texture(U"⚡"_emoji)}; // Added HolyAura and Lightning

  for (int k = 0; k < slots.size(); ++k) {
    int col = k % cols;
    int row = k / cols;
    RectF cell(startPos.x + col * cellSize, startPos.y + row * cellSize,
               cellSize, cellSize);

    if (slots[k].isWeapon) {
      // --- DRAW WEAPON ---
      cell.draw(Palette::Black).drawFrame(1, Palette::Gold);

      auto &w = m_weapons[slots[k].index];
      int typeIdx = (int)w->GetType();
      if (typeIdx >= 0 && typeIdx < 6) { // Updated to 6
        weaponIcons[typeIdx].resized(40).drawAt(cell.center());
      }

      // Level badge
      Circle(cell.tr(), 10).draw(Palette::Red);
      FontAsset(U"TitleFont")(w->GetLevel()).drawAt(cell.tr(), Palette::White);

      if (cell.leftClicked()) {
        selectedWeaponIndex = slots[k].index;
        isWeaponSelected = true;
      }

      if (cell.mouseOver() ||
          (isWeaponSelected && selectedWeaponIndex == slots[k].index)) {
        cell.drawFrame(2, Palette::Orange);
      }

    } else {
      // --- DRAW ITEM ---
      bool isDragging = (m_dragItemIndex == slots[k].index);
      bool isSelected = (m_selectedItemIndex == slots[k].index);

      // 選択状態に応じた背景色
      ColorF bgColor = Palette::White;
      if (isDragging)
        bgColor = Palette::Lightblue;
      else if (isSelected)
        bgColor = Palette::Lightyellow;

      cell.draw(bgColor).drawFrame(1, Palette::Gray);

      // Level badge for items
      int itemLevel = m_inventory[slots[k].index].level;

      ItemInfo info = GetItemInfo(slots[k].itemType, itemLevel);
      info.icon.resized(40).drawAt(cell.center());

      // 選択状態のハイライト
      if (isSelected) {
        cell.drawFrame(3, Palette::Green);
      }

      // レベルバッジ（最前面に描画）
      Circle(cell.tr(), 12).draw(Palette::Black);
      Circle(cell.tr(), 10).draw(Palette::Blue);
      FontAsset(U"TitleFont")(itemLevel).drawAt(12, cell.tr(), Palette::White);

      if (cell.mouseOver()) {
        if (!isSelected)
          cell.drawFrame(2, Palette::Orange);
        dName = info.name + U" Lv." + Format(itemLevel);
        dDesc = info.desc;
      }

      // クリックで選択
      if (cell.leftClicked()) {
        // 同じアイテムをクリックしたら選択解除、違うなら選択
        if (m_selectedItemIndex == slots[k].index) {
          m_selectedItemIndex = -1;
        } else {
          m_selectedItemIndex = slots[k].index;
          m_dragItemIndex = slots[k].index; // ドラッグ開始も兼ねる
        }
      }

      // Drag drop detection
      if (m_dragItemIndex >= 0 && m_dragItemIndex != slots[k].index) {
        if (cell.mouseOver() && MouseL.up()) {
          MergeItems(m_dragItemIndex, slots[k].index);
          m_dragItemIndex = -1;
          m_selectedItemIndex = -1;
          break;
        }
      }
    }
  }

  // Reset drag on mouse release
  if (MouseL.up()) {
    m_dragItemIndex = -1;
  }

  // Draw dragged item at cursor
  if (m_dragItemIndex >= 0 && m_dragItemIndex < (int)m_inventory.size()) {
    int dragLevel = m_inventory[m_dragItemIndex].level;
    ItemInfo info = GetItemInfo(m_inventory[m_dragItemIndex].type, dragLevel);
    info.icon.resized(40).drawAt(Cursor::Pos());
  }

  // Detail Box Display
  RectF detailBox(center.x - 350, center.y + 200, 700, 100);
  detailBox.draw(Palette::Darkslategray).drawFrame(1, Palette::White);

  // 選択中アイテムの情報を表示 (優先: 選択アイテム > ホバーアイテム > 選択武器)
  bool showUseButton = false;
  if (m_selectedItemIndex >= 0 &&
      m_selectedItemIndex < (int)m_inventory.size()) {
    int selType = m_inventory[m_selectedItemIndex].type;
    int selLevel = m_inventory[m_selectedItemIndex].level;
    ItemInfo selInfo = GetItemInfo(selType, selLevel);
    dName = selInfo.name + U" Lv." + Format(selLevel);
    dDesc = selInfo.desc;
    showUseButton = true;
  } else if (dName.isEmpty() && isWeaponSelected && selectedWeaponIndex >= 0 &&
             selectedWeaponIndex < (int)m_weapons.size()) {
    auto &w = m_weapons[selectedWeaponIndex];
    dName = w->GetName() + U" Lv." + Format(w->GetLevel());
    dDesc = w->GetDesc();
    dStats = w->GetStats();
  } else if (dName.isEmpty()) {
    dDesc = U"アイテムや武器を選択してください";
  }

  if (!dName.isEmpty()) {
    FontAsset(U"TitleFont")(dName).draw(detailBox.pos + Vec2(10, 5),
                                        Palette::Yellow);
    FontAsset(U"TitleFont")(dDesc).draw(detailBox.pos + Vec2(10, 35),
                                        Palette::White);

    // Draw Stats on the right side
    FontAsset(U"TitleFont")(dStats).draw(detailBox.pos + Vec2(400, 5),
                                         Palette::Cyan);
  } else {
    FontAsset(U"TitleFont")(dDesc).draw(detailBox.pos + Vec2(10, 25),
                                        Palette::Gray);
  }

  // 「つかう」「すてる」ボタン (アイテム選択時のみ表示)
  if (showUseButton) {
    Vec2 useButtonPos = detailBox.pos + Vec2(450, 30);
    if (SimpleGUI::Button(U"つかう", useButtonPos, 100)) {
      int indexToUse = m_selectedItemIndex;
      m_selectedItemIndex = -1;
      UseItem(indexToUse);
    }

    Vec2 sacrificeButtonPos = detailBox.pos + Vec2(560, 30);
    if (SimpleGUI::Button(U"すてる", sacrificeButtonPos, 100)) {
      int indexToSacrifice = m_selectedItemIndex;
      m_selectedItemIndex = -1;
      SacrificeItem(indexToSacrifice);
    }
  }
}

void Player::GachaItem() {
  const int GACHA_COST = 50;
  if (m_score < GACHA_COST)
    return;

  m_score -= GACHA_COST;
  int randomType = Random(0, 3); // Types 0-3
  m_inventory.push_back({randomType, 1});
}

void Player::MergeItems(int indexA, int indexB) {
  if (indexA < 0 || indexA >= m_inventory.size())
    return;
  if (indexB < 0 || indexB >= m_inventory.size())
    return;
  if (indexA == indexB)
    return;

  auto &itemA = m_inventory[indexA];
  auto &itemB = m_inventory[indexB];

  // Same type and same level required
  if (itemA.type != itemB.type || itemA.level != itemB.level)
    return;

  // Level up and remove one
  itemA.level++;
  m_inventory.erase(m_inventory.begin() + indexB);
}
