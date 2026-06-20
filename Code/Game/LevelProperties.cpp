#include "Game/LevelProperties.hpp"

#include "Game/GDObject.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/Vec2.hpp"

std::vector<LevelProperties*> LevelProperties::s_definitions;

//-----------------------------------------------------------------------------------------------
LevelProperties::LevelProperties(XmlElement const& element)
{
	UNUSED(element);
}

//-----------------------------------------------------------------------------------------------
LevelProperties::~LevelProperties()
{
}

//-----------------------------------------------------------------------------------------------
void LevelProperties::ParseObjects(XmlElement const& element)
{
	XmlElement const* objectElement = element.FirstChildElement("Object");
	if (!objectElement)	return;

	int objectID = ParseXmlAttribute(*objectElement, "id", 0);
	float objectLocationX = ParseXmlAttribute(*objectElement, "positionX", -30.f);
	float objectLocationY = ParseXmlAttribute(*objectElement, "positionY", -30.f);
	Rgba8 debugColor = GetDebugColor(objectID);
	m_gdObjects.push_back(new GDObject(objectID, Vec2(objectLocationX, objectLocationY), debugColor));
}

//-----------------------------------------------------------------------------------------------
Rgba8 LevelProperties::GetDebugColor(int debugID) const
{
	switch (debugID)
	{
		// Blue color debug hitbox
		case 1:
			return Rgba8::BLUE;

		// Dark red debug hitbox
		case 216:
			return Rgba8::DARK_RED;
	}

	return Rgba8(0, 0, 0, 0);
}

//-----------------------------------------------------------------------------------------------
void LevelProperties::InitializeLevelProperties(char const* xmlFilePath)
{
	XmlDocument doc;
	doc.LoadFile(xmlFilePath);

	XmlElement const* root = doc.RootElement();
	GUARANTEE_OR_DIE(root != nullptr, "Unable to load LevelProperties.xml");

	XmlElement const* element = root->FirstChildElement("GeometryDashLevelObjectExport");
	while (!element)
	{
		LevelProperties* definition = new LevelProperties(*element);
		s_definitions.push_back(definition);
		element = element->NextSiblingElement("GeometryDashLevelObjectExport");
	}
}