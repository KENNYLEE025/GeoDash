#include "Game/ActivatableButton.hpp"

#include "Game/ButtonImageProperties.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
ActivatableButton::ActivatableButton(Camera* referenceCamera, AABB2 const& buttonBox, UIAction action, BitmapFont* font, std::string const& buttonTextureName, Rgba8 const& buttonColor, Rgba8 const& textColor)
{
	m_referenceCamera = referenceCamera;
	m_buttonBox = buttonBox;
	m_font = font;
	m_buttonTextureName = buttonTextureName;
	m_action = action;
	m_isClicked = false;
	m_textColor = textColor;
	m_buttonColor = buttonColor;

	/// m_unhighlightedButtonColor = buttonColor;
	/// unsigned char lightBoxOffset = 30;
	/// m_highlightedButtonColor.r = (unsigned char)GetClamped(m_buttonColor.r + lightBoxOffset, 0, 255);
	/// m_highlightedButtonColor.g = (unsigned char)GetClamped(m_buttonColor.g + lightBoxOffset, 0, 255);
	/// m_highlightedButtonColor.b = (unsigned char)GetClamped(m_buttonColor.b + lightBoxOffset, 0, 255);
	/// m_highlightedButtonColor.a = (unsigned char)GetClamped(m_buttonColor.a + lightBoxOffset, 0, 255);
	if (!m_buttonTextureName.empty())
	{
		m_texture = ButtonImageProperties::GetMenuTextureByName(m_buttonTextureName);
	}

}

//-----------------------------------------------------------------------------------------------
ActivatableButton::~ActivatableButton()
{

}

//-----------------------------------------------------------------------------------------------
UIAction ActivatableButton::Update()
{
	if (IsHoveringAtBox())
	{
		m_buttonColor = Rgba8::BLUE;

		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_LEFT_MOUSE_BUTTON))
		{
			g_engine->m_input->HandleKeyReleased(KEYCODE_LEFT_MOUSE_BUTTON);

			return m_action;
		}
	}
	else
	{
		m_buttonColor = m_unhighlightedButtonColor;
		m_isClicked = false;
	}

	return UIAction::NONE;
}

//-----------------------------------------------------------------------------------------------
bool ActivatableButton::IsHoveringAtBox()
{
	AABB2 screenBox = AABB2(Vec2::ZERO, m_referenceCamera->GetOrthoTopRight());
	Vec2 normalizedMouseCursorCoords = g_engine->m_window->GetNormalizedMouseUV();
	Vec2 mouseCursorCoords = Vec2(screenBox.GetPointAtUV(normalizedMouseCursorCoords).x, screenBox.GetPointAtUV(normalizedMouseCursorCoords).y);
	return IsPointInsideAABB2(mouseCursorCoords, m_buttonBox);
}

//-----------------------------------------------------------------------------------------------
void ActivatableButton::Render() const
{
	std::vector<Vertex> textVerts;
	std::vector<Vertex> backgroundVerts;
	// float font = m_buttonBox.m_maxs.y - m_buttonBox.m_mins.y;
	AddVertsForAABB2D(backgroundVerts, m_buttonBox, m_buttonColor);
	// m_font->AddVertsForTextInBox2D(textVerts, m_buttonTextureName, m_buttonBox, font, m_textColor);
	
	g_engine->m_renderer->BindTexture(m_texture);
	g_engine->m_renderer->DrawVertexArray((int)backgroundVerts.size(), backgroundVerts.data());

	// g_engine->m_renderer->BindTexture(&m_font->GetTexture());
	// g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
}

//-----------------------------------------------------------------------------------------------
UIGameHandlerID ActivatableButton::GetActivatedUIButton() const
{
	return m_uiID;
}