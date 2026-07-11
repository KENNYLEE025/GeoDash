#include "Game/LevelProperties.hpp"

#include "Game/GDObject.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/Vec2.hpp"

std::vector<LevelProperties*> LevelProperties::s_definitions;

//-----------------------------------------------------------------------------------------------
LevelProperties::LevelProperties(XmlElement const& element)
{
	m_source = ParseXmlAttribute(element, "source", "");
	m_finishedPositionX = ParseXmlAttribute(element, "finishPositionX", 0.f);	
	m_defaultStartSpeed = ParseXmlAttribute(element, "defaultStartSpeed", 1);
	m_musicID = (MusicID)ParseXmlAttribute(element, "musicID", NO_MUSIC);
	ParseObjects(element);
}

//-----------------------------------------------------------------------------------------------
LevelProperties::~LevelProperties()
{
	for (GDObject* object : m_gdObjects)
	{
		delete object;
	}

	m_gdObjects.clear();
}

//-----------------------------------------------------------------------------------------------
void LevelProperties::ParseObjects(XmlElement const& element)
{
	XmlElement const* objectElement = element.FirstChildElement("Object");
	while (objectElement != nullptr)
	{
		int objectID = ParseXmlAttribute(*objectElement, "id", 0);
		float objectGDLocationX = ParseXmlAttribute(*objectElement, "positionX", -30.f);
		float objectGDLocationY = ParseXmlAttribute(*objectElement, "positionY", -30.f);
		float rotation = ParseXmlAttribute(*objectElement, "rotation", 0.f);
		int flipXValue = ParseXmlAttribute(*objectElement, "flipX", 0);
		int flipYValue = ParseXmlAttribute(*objectElement, "flipY", 0);

		bool flipX = flipXValue == 1 ? true : false;
		bool flipY = flipYValue == 1 ? true : false;

		m_gdObjects.push_back(new GDObject(objectID, Vec2(objectGDLocationX, objectGDLocationY), rotation, flipX, flipY));
		objectElement = objectElement->NextSiblingElement("Object");
	}
}

//-----------------------------------------------------------------------------------------------
void LevelProperties::InitializeLevelProperties(char const* xmlFilePath)
{
	XmlDocument doc;
	doc.LoadFile(xmlFilePath);

	XmlElement const* root = doc.RootElement();
	GUARANTEE_OR_DIE(root != nullptr, "Unable to load LevelProperties.xml");

	XmlElement const* element = root->FirstChildElement("Level");
	while (element != nullptr)
	{
		LevelProperties* definition = new LevelProperties(*element);
		s_definitions.push_back(definition);
		element = element->NextSiblingElement("Level");
	}
}

//-----------------------------------------------------------------------------------------------
LevelProperties* LevelProperties::GetByIndex(int index)
{
	if (index < 0 || index >= (int)s_definitions.size())
	{
		return nullptr;
	}

	return s_definitions[index];
}

//-----------------------------------------------------------------------------------------------
LevelProperties* LevelProperties::GetByLevelName(std::string const& levelName)
{
	for (LevelProperties* definition : s_definitions)
	{
		if (definition && definition->m_source == levelName)
		{
			return definition;
		}
	}

	return nullptr;
}