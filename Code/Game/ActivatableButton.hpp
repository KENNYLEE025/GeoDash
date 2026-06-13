#pragma once

#include "Game/UIGameHandlerID.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <string>

class ActivatableButton
{
public:
	ActivatableButton() = default;
	ActivatableButton(Camera* referenceCamera, AABB2 const& buttonBox, UIGameHandlerID uiid, BitmapFont* font, std::string const& text, Rgba8 const& button, Rgba8 const& textColor);
	~ActivatableButton();

	void Update(UIGameHandlerID& handlerID);
	bool IsHoveringAtBox();
	void Render() const;

	UIGameHandlerID GetActivatedUIButton() const;

public:
	Camera*				m_referenceCamera;
	AABB2				m_buttonBox;
	BitmapFont*			m_font;
	std::string			m_text;
	UIGameHandlerID		m_uiID;
	Rgba8				m_textColor;
	Rgba8				m_buttonColor;
	bool				m_isClicked = false;

private:
	Rgba8				m_unhighlightedButtonColor;
	Rgba8				m_highlightedButtonColor;
};