#pragma once

#include "GameOBj.h"

class EnemySpawner : public GameOBJ
{
private:
	int m_type;
	Stopwatch m_spawnTimer; // ????????
	double m_spawnInterval = 3.0; // ?????????

public:
	EnemySpawner(GameWorld* owner, const Vec2& position);

	// ????????
	void updete(double deltaTime) override;

	// ??
	void draw() const override;
};
