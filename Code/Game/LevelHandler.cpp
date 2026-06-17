#include "Game/LevelHandler.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
LevelHandler::LevelHandler(Game* owner, int levelID, LevelProperties* levelProperties)
	: m_owner(owner)
	, m_levelProperties(levelProperties)
{
	m_levelID = levelID;
	if (!m_levelProperties)
	{
		ERROR_AND_DIE("LevelProperties was null");
	}
}

//-----------------------------------------------------------------------------------------------
LevelHandler::~LevelHandler()
{
}