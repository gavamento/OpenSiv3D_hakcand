#include "stdafx.h"
#include "GameOBj.h"
#include "collision.h"

GameOBJ::GameOBJ(GameWorld* owner, const std::string& tag)
	: m_owner(owner)
	, m_tag(tag)
	, m_position(0, 0)
	, m_is_dil(false)
{
}

GameOBJ::~GameOBJ() = default;

