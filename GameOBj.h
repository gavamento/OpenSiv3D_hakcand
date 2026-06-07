#pragma once

#include "stdafx.h"
#include <memory>
#include "collision.h"

class GameWorld;

class GameOBJ
{
private:
	Vec2 m_position;
	GameWorld* m_owner;
	std::string m_tag;
	bool m_is_dil = false;
	std::unique_ptr<Collision> m_collision;

public:
	GameOBJ(GameWorld* owner, const std::string& tag);
	virtual ~GameOBJ();

	// オーナーの取得
	GameWorld* GetOwner() const { return m_owner; }

	// タグの取得
	const std::string& GetTag() const { return m_tag; }

	// 座標の設定
	void SetPosition(const Vec2& position) { m_position = position; }

	// 座標の取得
	const Vec2& GetPosition() const { return m_position; }

	// 更新（更新時間）
	virtual void updete(double deltaTime) = 0;

	// 描画
	virtual void draw() const = 0;

	// 削除可能か？
	bool IsDestroy() const { return m_is_dil; }

	// 削除する
	void Destroy() { m_is_dil = true; }

	// ダメージ
	virtual void Damage(int damage) {}

	// コリジョンの取得
	Collision* GetCollision() const { return m_collision.get(); }

	// コリジョンの設定
	void SetCollision(std::unique_ptr<Collision> collision) { m_collision = std::move(collision); }
};

