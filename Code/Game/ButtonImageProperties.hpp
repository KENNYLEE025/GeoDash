#pragma once 

#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Renderer/Texture.hpp"

//-----------------------------------------------------------------------------------------------
class ButtonImageProperties
{
public:
	ButtonImageProperties() = default;
	ButtonImageProperties(XmlElement const& element);
	~ButtonImageProperties();

	static void InitializeButtonImageProperties(char const* xmlFilePath);
	static Texture* GetMenuTextureByName(std::string const& menuTextureName);

public:
	static std::vector<ButtonImageProperties*> s_definitions;

public:
	std::string m_menuTextureName;
	std::string m_imagePath;
	Texture* m_texture = nullptr;
};