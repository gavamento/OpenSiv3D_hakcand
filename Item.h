
#pragma once

#include "GameOBj.h"

class Item : public GameOBJ {
private:
	Stopwatch m_ItemCooldown; // 攻撃クール

	int m_type;
	const struct ITEMLIST {
		Texture Hele{ U"🌰"_emoji };
		Texture box{ U"📦"_emoji };
		Texture wepon{ U"🏹"_emoji };
		Texture item4{ U"🐕"_emoji };
	};

public:
	Item(GameWorld* owner, const Vec2& position, int type = 0);

	// 更新（更新時間）
	void updete(double deltaTime) override;

	// 描画
	void draw() const override;
};
