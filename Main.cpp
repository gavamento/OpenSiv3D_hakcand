#include "EnemySpawner.h"
#include "EnemySpawner2.h"
#include "GameWorld.h"
#include "Item.h"
#include "Player.h"
#include "stdafx.h"


void Main() {
  // 背景の色を設定する | Set the background color
  Scene::SetBackground(ColorF{0.6, 0.8, 0.7});
  Window::Resize(1280, 720);

  // フォントの登録
  FontAsset::Register(U"TitleFont", 20, Typeface::Bold);

  // ゲームワールドを作成
  GameWorld gameWorld;

  // プレイヤーを作成して登録
  auto playerUnique = std::make_unique<Player>(&gameWorld, Scene::Center());
  Player *player = playerUnique.get(); // 生ポインタを保持
  gameWorld.RegisterGameObject(std::move(playerUnique));

  // エネミー発生器を作成して登録
  auto enemySpawner =
      std::make_unique<EnemySpawner>(&gameWorld, Vec2{100, 100});
  gameWorld.RegisterGameObject(std::move(enemySpawner));

  // エネミー発生器2を作成して登録（別の種類のエネミーを生成）
  auto enemySpawner2 = std::make_unique<EnemySpawner2>(
      &gameWorld, Vec2{Scene::Width() - 100, 100});
  gameWorld.RegisterGameObject(std::move(enemySpawner2));

  // アイテムを作成して登録 (Sample items)
  gameWorld.RegisterGameObject(
      std::make_unique<Item>(&gameWorld, Vec2{300, 300}, 0)); // Heal
  gameWorld.RegisterGameObject(
      std::make_unique<Item>(&gameWorld, Vec2{500, 400}, 1)); // XP
  gameWorld.RegisterGameObject(std::make_unique<Item>(
      &gameWorld, Vec2{700, 200}, 2)); // Weapon Upgrade (Old type but usable)
  gameWorld.RegisterGameObject(std::make_unique<Item>(
      &gameWorld, Vec2{600, 300}, 3)); // Add Weapon (Old type)

  // Create Timer
  Stopwatch gameTimer;
  gameTimer.start();

  // メインループ
  while (System::Update()) {
    bool isGameUpdated = false;
    // ゲームワールドの更新（更新時間を渡す）
    // レベルアップメニューまたはインベントリ表示中は更新しない
    if (!player->IsLevelUpMenuOpen() && !player->IsInventoryOpen()) {
      const double deltaTime = Scene::DeltaTime();
      if (deltaTime > 0.0) {
        gameWorld.Update(deltaTime);
        isGameUpdated = true;
      }
    }

    // ゲームワールドの描画
    gameWorld.Draw();

    // UI Draw (Time & Score)
    FontAsset(U"TitleFont")(U"TIME: " + gameTimer.format(U"MM:ss"))
        .draw(0, 0, Palette::White);
    FontAsset(U"TitleFont")(U"SCORE: " + Format(player->GetScore()))
        .draw(0, 24, Palette::White);

    // レベルアップメニューの描画と処理
    if (player->IsLevelUpMenuOpen()) {
      // 半透明の背景
      Rect(Scene::Size()).draw(ColorF{0, 0, 0, 0.5});

      FontAsset(U"TitleFont")(U"LEVEL UP! Choose an upgrade:")
          .drawAt(Scene::Center().x, 100);

      // 選択肢の描画（3枚のカード）
      // 中央揃えで配置
      int count = (int)player->m_currentUpgradeOptions.size();
      double cardWidth = 250;
      double cardHeight = 350;
      double spacing = 20;
      double totalWidth = count * cardWidth + (count - 1) * spacing;
      Vec2 startPos(Scene::Center().x - totalWidth / 2.0, 150);

      for (int i = 0; i < count; ++i) {
        RectF card(startPos.x + i * (cardWidth + spacing), startPos.y,
                   cardWidth, cardHeight);

        // マウスオーバーとクリック
        bool hover = card.mouseOver();
        card.draw(hover ? Palette::Lightgoldenrodyellow : Palette::White)
            .drawFrame(2, Palette::Gold);

        // テキスト情報
        auto &opt = player->m_currentUpgradeOptions[i];
        FontAsset(U"TitleFont")(opt.name).drawAt(card.centerX(), card.y + 40,
                                                 Palette::Black);
        FontAsset(U"TitleFont")(opt.desc).draw(
            Arg::topLeft = Vec2(card.x + 10, card.y + 80), Palette::Darkgray);

        if (hover && MouseL.down()) {
          player->ApplyUpgrade(i);
          break;
        }
      }
    }

    // インベントリの処理と描画
    if (player->IsInventoryOpen()) {
      // ゲーム更新が行われたフレームはインベントリの入力更新を行わない（Bキー重複防止）
      if (!isGameUpdated) {
        player->UpdateInventory();
      }
      player->DrawInventory();
    }
  }
}
