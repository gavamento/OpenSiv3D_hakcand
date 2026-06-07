#include "stdafx.h"
#include "EnemySpawner.h"
#include "GameWorld.h"
#include "Enemy.h"
#include "Player.h"

EnemySpawner::EnemySpawner(GameWorld* owner, const Vec2& position)
	: GameOBJ(owner, "EnemySpawner")
	, m_type(0)
{
	SetPosition(position);
	m_spawnTimer.start();
}

void EnemySpawner::updete(double deltaTime)
{
	// ??????????????
	if (m_spawnTimer.sF() >= m_spawnInterval)
	{
		// ????????
		auto players = GetOwner()->GetGameObjects("Player");
		if (!players.empty())
		{
			Player* player = dynamic_cast<Player*>(players[0]);
			if (player)
			{
				// ???????????????????????
				Vec2 spawnPos = GetPosition() + RandomVec2(Circle(0, 0, 50));
				auto enemy = std::make_unique<Enemy>(GetOwner(), spawnPos, player);
				GetOwner()->RegisterGameObject(std::move(enemy));
			}
		}
		m_spawnTimer.restart();
	}
}

void EnemySpawner::draw() const
{
	// ??????????
	Circle(GetPosition(), 10).draw(Palette::Yellow);
	Circle(GetPosition(), 10).drawFrame(2, Palette::Orange);
}
