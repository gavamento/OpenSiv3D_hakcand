#pragma once

#include "GameOBj.h"

class EnemySpawner2 : public GameOBJ
{
private:
	int m_type;
	Stopwatch m_spawnTimer; // スポーンタイマー
	double m_spawnInterval = 4.0; // スポーン間隔（秒）（通常の発生器より長い）

public:
	EnemySpawner2(GameWorld* owner, const Vec2& position);

	// 更新（更新時間）
	void updete(double deltaTime) override;

	// 描画
	void draw() const override;
};

