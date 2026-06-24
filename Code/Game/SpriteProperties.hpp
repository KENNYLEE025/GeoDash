#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Renderer/Texture.hpp"

#include <map>

//-----------------------------------------------------------------------------------------------
class SpriteProperties
{
public:
	SpriteProperties() = default;
	SpriteProperties(XmlElement const& element);
	~SpriteProperties();

	void LoadSpriteFromFilePath();

public:
	static void InitializeSpriteProperties(char const* xmlFilePath);
	static SpriteProperties const* GetByID(int objectID);

public:
	int m_objectID = -1;
	AABB2 m_spriteLocalHitbox;
	Rgba8 m_hitboxLocalColor;
	std::string m_imagePath;
	Texture* m_texture = nullptr;

public:
	static std::map<int, SpriteProperties*> s_definitions;
};