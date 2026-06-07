//==========================================================================================
//                          xp.h
// DX21 / AKITA REON
//					経験値
//07/04/2025
//==========================================================================================
#ifndef XP_H
#define XP_H

#include "GameOBj.h"
#include "stdafx.h"


class XP : public GameOBJ {
public:
  XP(GameWorld *owner, const Vec2 &position);
  ~XP();

  // 更新（更新時間）
  void updete(double deltaTime) override;

  // 描画
  void draw() const override;

private:
  const Texture xpemoji1{U"⭐"_emoji};
};

#endif // !XP_H
