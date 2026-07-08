#include "Game/ButtonImageProperties.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
std::vector<ButtonImageProperties*> ButtonImageProperties::s_definitions;

//-----------------------------------------------------------------------------------------------
ButtonImageProperties::ButtonImageProperties(XmlElement const& element)
{
	m_menuTextureName = ParseXmlAttribute(element, "name", "");
	m_imagePath = ParseXmlAttribute(element, "image", "");
	GUARANTEE_OR_DIE(!m_menuTextureName.empty(), "Cannot find menu texture name");
	GUARANTEE_OR_DIE(!m_imagePath.empty(), "Cannot find file path for menu texture");
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile(m_imagePath.c_str());
}

//-----------------------------------------------------------------------------------------------
ButtonImageProperties::~ButtonImageProperties()
{
}

//-----------------------------------------------------------------------------------------------
void ButtonImageProperties::InitializeButtonImageProperties(char const* xmlFilePath)
{
	XmlDocument doc;
	doc.LoadFile(xmlFilePath);

	XmlElement const* root = doc.RootElement();
	GUARANTEE_OR_DIE(root != nullptr, "Unable to load MenuTextures.xml");

	XmlElement const* element = root->FirstChildElement("Texture");
	while (element)
	{
		ButtonImageProperties* definition = new ButtonImageProperties(*element);
		s_definitions.push_back(definition);
		element = element->NextSiblingElement("Texture");
	}
}

//-----------------------------------------------------------------------------------------------
Texture* ButtonImageProperties::GetMenuTextureByName(std::string const& menuTextureName)
{
	for (ButtonImageProperties* definition : s_definitions)
	{
		if (definition && definition->m_menuTextureName == menuTextureName)
		{
			return definition->m_texture;
		}
	}
	return nullptr;
}
