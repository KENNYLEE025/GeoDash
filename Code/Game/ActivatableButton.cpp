#include "Game/ActivatableButton.hpp"

#include "Game/ButtonImageProperties.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <vector>
#include "Game.hpp"

//-----------------------------------------------------------------------------------------------
ActivatableButton::ActivatableButton(UIHandler* owner, Camera* referenceCamera, AABB2 const& buttonBox, UIAction action, BitmapFont* font, std::string const& buttonTextureName, Rgba8 const& buttonColor, Rgba8 const& textColor)
	: m_owner(owner)
{
	m_referenceCamera = referenceCamera;
	m_buttonBox = buttonBox;
	m_font = font;
	m_buttonTextureName = buttonTextureName;
	m_action = action;
	m_isClicked = false;
	m_textColor = textColor;
	m_buttonColor = buttonColor;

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
		m_buttonColor = Rgba8(200, 200, 200, 200);
		if (m_buttonTextureName == "SliderButton_SFX" && g_engine->m_input->isKeyDown(KEYCODE_LEFT_MOUSE_BUTTON))
		{
			float minX = m_owner->m_screenCamera->GetOrthoTopRight().x * 0.5f * 0.75f;
			float maxX = m_owner->m_screenCamera->GetOrthoTopRight().x * 0.5f * 1.33f;
			AABB2 screenBox = AABB2(m_referenceCamera->GetOrthoBottomLeft(), m_referenceCamera->GetOrthoTopRight());
			Vec2 mousePos = g_engine->m_window->GetNormalizedMouseUV();
			Vec2 mousePosition = g_engine->m_window->GetNormalizedMouseUV();
			Vec2 windowPosition = screenBox.GetPointAtUV(mousePos);
			Vec2 boxCenter = m_buttonBox.GetCenter();
			windowPosition.x = GetClamped(windowPosition.x, minX, maxX);
			m_buttonBox = AABB2(windowPosition.x - SLIDER_BUTTON_HALF_SIZE, boxCenter.y - SLIDER_BUTTON_HALF_SIZE, windowPosition.x + SLIDER_BUTTON_HALF_SIZE, boxCenter.y + SLIDER_BUTTON_HALF_SIZE);

			AudioHandler* audioHandler = m_owner->m_owner->m_audioHandler;
			if (audioHandler)
			{
				float soundVolume = RangeMapClamped(windowPosition.x, minX, maxX, 0.f, 1.f);
				audioHandler->m_soundEffectVolume = soundVolume;
				audioHandler->ChangeSoundEffectVolume(soundVolume);
			}
			return UIAction::NOTHING;
		}
		if (m_buttonTextureName == "SliderButton_Music" && g_engine->m_input->isKeyDown(KEYCODE_LEFT_MOUSE_BUTTON))
		{
			float minX = m_owner->m_screenCamera->GetOrthoTopRight().x * 0.5f * 0.75f;
			float maxX = m_owner->m_screenCamera->GetOrthoTopRight().x * 0.5f * 1.33f;
			AABB2 screenBox = AABB2(m_referenceCamera->GetOrthoBottomLeft(), m_referenceCamera->GetOrthoTopRight());
			Vec2 mousePos = g_engine->m_window->GetNormalizedMouseUV();
			Vec2 mousePosition = g_engine->m_window->GetNormalizedMouseUV();
			Vec2 windowPosition = screenBox.GetPointAtUV(mousePos);
			Vec2 boxCenter = m_buttonBox.GetCenter();
			windowPosition.x = GetClamped(windowPosition.x, minX, maxX);
			m_buttonBox = AABB2(windowPosition.x - SLIDER_BUTTON_HALF_SIZE, boxCenter.y - SLIDER_BUTTON_HALF_SIZE, windowPosition.x + SLIDER_BUTTON_HALF_SIZE, boxCenter.y + SLIDER_BUTTON_HALF_SIZE);

			AudioHandler* audioHandler = m_owner->m_owner->m_audioHandler;
			if (audioHandler)
			{
				float soundVolume = RangeMapClamped(windowPosition.x, minX, maxX, 0.f, 1.f);
				audioHandler->m_musicVolume = soundVolume;
				audioHandler->ChangeMusicVolume(soundVolume);
			}
			return UIAction::NOTHING;
		}

		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_LEFT_MOUSE_BUTTON))
		{
			g_engine->m_input->HandleKeyReleased(KEYCODE_LEFT_MOUSE_BUTTON);
			m_isClicked = true;
			return m_action;
		}	
	}
	else
	{
		m_buttonColor = m_unhighlightedButtonColor;
		m_isClicked = false;
	}

	return UIAction::NOTHING;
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