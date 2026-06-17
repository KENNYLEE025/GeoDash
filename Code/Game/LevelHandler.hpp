#pragma once

#include "Game/Game.hpp"
#include "Game/GDObject.hpp"
#include "Game/LevelProperties.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
class LevelHandler
{
public:
	LevelHandler() = default;
	LevelHandler(Game* owner, int levelID, LevelProperties* levelProperties);
	~LevelHandler();


public:
	Game* m_owner = nullptr;
	LevelProperties* m_levelProperties = nullptr;

	int m_levelID;
	std::vector<GDObject> m_objects;
};