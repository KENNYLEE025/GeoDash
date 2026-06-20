#pragma once

#include "Game/GDObject.hpp"
#include "Engine/Core/XmlUtils.hpp"

//-----------------------------------------------------------------------------------------------
class LevelProperties
{
public:
	LevelProperties() = default;
	LevelProperties(XmlElement const& element);
	~LevelProperties();

	void ParseObjects(XmlElement const& element);

	Rgba8 GetDebugColor(int debugID) const;

public:
	static void InitializeLevelProperties(char const* xmlFilePath);
	static LevelProperties* GetByName(std::string const& name);

public:
	static std::vector<LevelProperties*> s_definitions;

public:
	std::vector<GDObject*> m_gdObjects;
	std::vector<std::string> m_levelName;
};