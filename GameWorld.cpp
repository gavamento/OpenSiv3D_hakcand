#include "stdafx.h"
#include "GameWorld.h"
#include "GameOBj.h"
#include "collision.h"
#include <algorithm>

void GameWorld::RegisterGameObject(std::unique_ptr<GameOBJ> gameObject)
{
	// Update中に呼び出された場合は、保留リストに追加
	// 実際の実装では、Update中かどうかを追跡する必要があるが、
	// 簡易実装として常に保留リストに追加し、Updateの最後に統合する
	m_pendingAdditions.push_back(std::move(gameObject));
}

GameObjectList GameWorld::GetGameObjects(const std::string& tag) const
{
	GameObjectList result;
	for (const auto& obj : m_gameObjects)
	{
		if (obj && !obj->IsDestroy() && obj->GetTag() == tag)
		{
			result.push_back(obj.get());
		}
	}
	// ???????????????
	for (const auto& obj : m_pendingAdditions)
	{
		if (obj && !obj->IsDestroy() && obj->GetTag() == tag)
		{
			result.push_back(obj.get());
		}
	}
	return result;
}

GameObjectList GameWorld::GetGameObjects(Collision* collision) const
{
	GameObjectList result;
	if (collision == nullptr)
	{
		return result;
	}

	for (const auto& obj : m_gameObjects)
	{
		if (obj && !obj->IsDestroy())
		{
			Collision* objCollision = obj->GetCollision();
			if (objCollision != nullptr)
			{
				// ???????????????????????
				// ????????Collision????IsOverlap?????????
				result.push_back(obj.get());
			}
		}
	}
	return result;
}

void GameWorld::Update(double deltaTime)
{
	// ????
	for (auto& obj : m_gameObjects)
	{
		if (obj && !obj->IsDestroy())
		{
			try
			{
				obj->updete(deltaTime);
			}
			catch (...)
			{
				// ??????????????????????
				if (obj)
				{
					obj->Destroy();
				}
			}
		}
	}

	// 削除されたオブジェクトを削除
	m_gameObjects.erase(
		std::remove_if(m_gameObjects.begin(), m_gameObjects.end(),
			[](const std::unique_ptr<GameOBJ>& obj) { return obj && obj->IsDestroy(); }),
		m_gameObjects.end()
	);

	// 保留中のオブジェクトを追加
	for (auto& obj : m_pendingAdditions)
	{
		m_gameObjects.push_back(std::move(obj));
	}
	m_pendingAdditions.clear();
}

void GameWorld::Draw() const
{
	for (const auto& obj : m_gameObjects)
	{
		if (obj && !obj->IsDestroy())
		{
			try
			{
				obj->draw();
			}
			catch (...)
			{
				// ????????????
			}
		}
	}
}
