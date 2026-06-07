#include "stdafx.h"
#include "EnemySpawner2.h"
#include "GameWorld.h"
#include "Enemy2.h"
#include "Player.h"

EnemySpawner2::EnemySpawner2(GameWorld* owner, const Vec2& position)
	: GameOBJ(owner, "EnemySpawner2")
	, m_type(0)
{
	SetPosition(position);
	m_spawnTimer.start();
}

void EnemySpawner2::updete(double deltaTime)
{
	// 一定時間ごとにエネミー2を生成
	if (m_spawnTimer.sF() >= m_spawnInterval)
	{
		// プレイヤーを取得
		auto players = GetOwner()->GetGameObjects("Player");
		if (!players.empty())
		{
			Player* player = dynamic_cast<Player*>(players[0]);
			if (player)
			{
				// エネミー2を生成（発生器の周囲にランダムに配置）
				Vec2 spawnPos = GetPosition() + RandomVec2(Circle(0, 0, 50));
				auto enemy = std::make_unique<Enemy2>(GetOwner(), spawnPos, player);
				GetOwner()->RegisterGameObject(std::move(enemy));
			}
		}
		m_spawnTimer.restart();
	}
}

void EnemySpawner2::draw() const
{
	// エネミー発生器2の描画（緑色で区別）
	Circle(GetPosition(), 10).draw(Palette::Green);
	Circle(GetPosition(), 10).drawFrame(2, Palette::Lime);
}

