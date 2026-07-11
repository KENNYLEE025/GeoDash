#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Renderer/Texture.hpp"

#include <map>

//-----------------------------------------------------------------------------------------------
enum SpriteMetaData
{
	NORMAL,
	PLATFORM,
	HAZARD,
	PAD,
	RING,
	DECO,
	SPEED,
	LEVEL_COMPLETE
};

//-----------------------------------------------------------------------------------------------
class SpriteProperties
{
public:
	SpriteProperties() = default;
	SpriteProperties(XmlElement const& element);
	~SpriteProperties();

	void LoadSpriteFromFilePath();
	SpriteMetaData ParseMetadata(int objectID);

public:
	static void InitializeSpriteProperties(char const* xmlFilePath);
	static SpriteProperties const* GetByID(int objectID);

public:
	int m_objectID = -1;
	AABB2 m_spriteLocalHitbox;
	AABB2 m_textureCosmeticBox;
	Rgba8 m_hitboxLocalColor;
	std::string m_imagePath;
	Texture* m_texture = nullptr;
	SpriteMetaData m_metaData = NORMAL;

public:
	static std::map<int, SpriteProperties*> s_definitions;
};