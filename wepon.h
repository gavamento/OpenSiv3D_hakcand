//==========================================================================================
//                          wepon.h
//DX21 / AKITA REON
//					武器							07/04/2025
//==========================================================================================
#ifndef WEPON_H
#define WEPON_H

#include "GameOBj.h"
class Wepon : public GameOBJ
{
private:
	int m_type;
	const struct WEPONLIST
	{
		Texture bow{ U"🏹"_emoji };
		Texture sword{ U"⚔️"_emoji };
		Texture axe{ U"🪓"_emoji };
		Texture spear{ U"🗡️"_emoji };
	};
	
public:
	Wepon(GameWorld* owner, const Vec2& position);
	// 更新（更新時間）
	void updete(double deltaTime) override;
	// 描画
	void draw() const override;

	WEPONLIST GetWeponList() const { return WEPONLIST{}; }



};


#endif // !WEPON_H
