#pragma once

#include "Game/UIHandler.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <string>

class UIHandler;

class ActivatableButton
{
public:
	ActivatableButton() = default;
	ActivatableButton(UIHandler* owner, Camera* referenceCamera, AABB2 const& buttonBox, UIAction action, BitmapFont* font, std::string const& buttonTextureName, Rgba8 const& button, Rgba8 const& textColor);
	~ActivatableButton();

	UIAction	Update();
	void		Render() const;
	
	bool			IsHoveringAtBox();
	UIGameHandlerID GetActivatedUIButton() const;

public:
	UIHandler* m_owner;
	Camera*				m_referenceCamera;
	AABB2				m_buttonBox;
	BitmapFont*			m_font;
	std::string			m_buttonTextureName;
	UIGameHandlerID		m_uiID;
	UIAction			m_action;
	Rgba8				m_textColor;
	Rgba8				m_buttonColor;
	bool				m_isClicked = false;
	Texture*			m_texture = nullptr;

private:
	Rgba8				m_unhighlightedButtonColor;
};