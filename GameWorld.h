#pragma once

#include "stdafx.h"
#include <vector>
#include <memory>

class GameOBJ;
class Collision;

// ゲームオブジェクトリストの型定義
using GameObjectList = std::vector<GameOBJ*>;

class GameWorld
{
private:
	std::vector<std::unique_ptr<GameOBJ>> m_gameObjects;
	std::vector<std::unique_ptr<GameOBJ>> m_pendingAdditions; // Update中に追加されるオブジェクト

public:
	// ゲームオブジェクトの登録
	void RegisterGameObject(std::unique_ptr<GameOBJ> gameObject);

	// ゲームオブジェクトの取得（タグ）
	GameObjectList GetGameObjects(const std::string& tag) const;

	// ゲームオブジェクトの取得（コリジョン）
	GameObjectList GetGameObjects(Collision* collision) const;

	// 更新（更新時間）
	void Update(double deltaTime);

	// 描画
	void Draw() const;
};

