#include "Game/SpriteProperties.hpp"

#include "Game/GameUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
std::map<int, SpriteProperties*> SpriteProperties::s_definitions;

//-----------------------------------------------------------------------------------------------
SpriteProperties::SpriteProperties(XmlElement const& element)
{
	m_objectID = ParseXmlAttribute(element, "id", 0);
	Vec2 localHitboxMins = ParseXmlAttribute(element, "hitboxMins", Vec2::ZERO);
	Vec2 localHitboxMaxs = ParseXmlAttribute(element, "hitboxMaxs", Vec2::ZERO);
	m_spriteLocalHitbox = AABB2(localHitboxMins, localHitboxMaxs);
	m_hitboxLocalColor = ParseXmlAttribute(element, "debugColor", Rgba8::WHITE);
	m_imagePath = ParseXmlAttribute(element, "image", "");
	if (!m_imagePath.empty())
	{
		LoadSpriteFromFilePath();
	}

	Vec2 textureMins = ParseXmlAttribute(element, "textureMins", Vec2::ZERO);
	Vec2 textureMaxs = ParseXmlAttribute(element, "textureMaxs", Vec2::ZERO);
	m_textureCosmeticBox = AABB2(textureMins, textureMaxs);

	m_metaData = ParseMetadata(m_objectID);
}

//-----------------------------------------------------------------------------------------------
SpriteProperties::~SpriteProperties()
{
}

//-----------------------------------------------------------------------------------------------
void SpriteProperties::LoadSpriteFromFilePath()
{
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile(m_imagePath.c_str());

	if (!m_texture)
	{
		DebuggerPrintf("Test");
	}
}

//-----------------------------------------------------------------------------------------------
SpriteMetaData SpriteProperties::ParseMetadata(int objectID)
{
	switch (objectID)
	{
		// PLATFORMS
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 40:
		case 83:
		case 90:
		case 662:

		// Debug
		case 41:
			return PLATFORM;

		// HAZARD
		case 8:
		case 39:
		case 216:
		case 217:
			return HAZARD;

		// RING
		case 36:
		case 84:
		case 141:
			return RING;

		// PAD
		case 35:
		case 67:
		case 140:
			return PAD;

		case 5:
			return DECO;
			
		case 200:
		case 201:
		case 202:
		case 203:
		case 1334:
			return SPEED;

		default:
			return NORMAL;
	}
}

//-----------------------------------------------------------------------------------------------
void SpriteProperties::InitializeSpriteProperties(char const* xmlFilePath)
{
	XmlDocument doc;
	doc.LoadFile(xmlFilePath);

	XmlElement const* root = doc.RootElement();
	GUARANTEE_OR_DIE(root != nullptr, "Unable to load SpriteProperties");

	XmlElement const* element = root->FirstChildElement("Property");
	while (element)
	{
 		SpriteProperties* definition = new SpriteProperties(*element);
		s_definitions[definition->m_objectID] = definition;
		element = element->NextSiblingElement("Property");
	}
}

//-----------------------------------------------------------------------------------------------
SpriteProperties const* SpriteProperties::GetByID(int objectID)
{
	std::map<int, SpriteProperties*>::const_iterator iter = s_definitions.find(objectID);

	if (iter == s_definitions.end())
	{
		return nullptr;
	}

	return iter->second;
}
