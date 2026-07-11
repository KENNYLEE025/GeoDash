#pragma once

#include "Game/AudioProperties.hpp"
#include "Game/GDObject.hpp"
#include "Engine/Core/XmlUtils.hpp"

//-----------------------------------------------------------------------------------------------
class LevelProperties
{
public:
	LevelProperties() = default;
	LevelProperties(XmlElement const& element);
	~LevelProperties();

	void				ParseObjects(XmlElement const& element);

public:
	static void				InitializeLevelProperties(char const* xmlFilePath);
	static LevelProperties*	GetByIndex(int index);
	static LevelProperties*	GetByLevelName(std::string const& levelName);

public:
	static std::vector<LevelProperties*> s_definitions;

public:
	std::string m_source;
	std::vector<GDObject*> m_gdObjects;
	float m_finishedPositionX = 0.f;
	int m_defaultStartSpeed = 1;
	MusicID m_musicID = NO_MUSIC;
};