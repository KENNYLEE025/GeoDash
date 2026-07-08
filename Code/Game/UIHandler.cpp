#include "Game/UIHandler.hpp"

#include "Game/GameCommon.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Player.hpp"
#include "App.hpp"
#include <Engine/Math/MathUtils.hpp>


//-----------------------------------------------------------------------------------------------
UIHandler::UIHandler(Game* owner, Camera* screenCamera, BitmapFont* font)
	: m_owner(owner)
	, m_bitmapFont(font)
{
 	m_screenCamera = screenCamera;
	CreateAllUIElements();
}

//-----------------------------------------------------------------------------------------------
UIHandler::~UIHandler()
{
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateAllUIElements()
{
	m_uiElements.resize((int)UIGameHandlerID::COUNT);

	CreateEachUIElementForID(UIGameHandlerID::MAIN_MENU);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_SELECT);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_WHITEBOX);
	CreateEachUIElementForID(UIGameHandlerID::PAUSED_MENU);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_CRASH);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_COMPLETE);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateEachUIElementForID(UIGameHandlerID uiID)
{
	std::vector<Vertex>& plainTextVerts = GetUIElementID(uiID).m_uiPlainTextVerts;
	plainTextVerts.clear();

	std::vector<ActivatableButton*>& activatableButtonVerts = GetUIElementID(uiID).m_uiButtons;
	for (ActivatableButton* activatableButton : activatableButtonVerts)
	{
		delete activatableButton;
		activatableButton = nullptr;
	}

	// Frequently used variables for construction
	float plainTextFontSize = 16.f;
	Vec2 screenCenter = Vec2(m_screenCamera->GetOrthoTopRight().x * 0.5f, m_screenCamera->GetOrthoTopRight().y * 0.5f);
	// float defaultScreenPadding = 20.f;
	Rgba8 defaultTextColor = Rgba8::WHITE;
	Rgba8 defaultBoxColor = Rgba8::GRAY;

	if (uiID == UIGameHandlerID::MAIN_MENU)
	{
		float creditsFont = 12.f;

		// Text
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Attract screen for GeoDash", Vec2(504.f, 596.f), plainTextFontSize, Rgba8(127, 127, 0, 255));
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Attract screen for GeoDash", Vec2(500.f, 600.f), plainTextFontSize, Rgba8(255, 255, 0, 255));
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press START or SPACEBAR to enter game state", Vec2(352.f, 198.f), plainTextFontSize, Rgba8::GRAY);
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press START or SPACEBAR to enter game state", Vec2(350.f, 200.f), plainTextFontSize, Rgba8::WHITE);
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press ESC to close game state", Vec2(352.f, 98.f),  plainTextFontSize, Rgba8::GRAY);
		// m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press ESC to close game state", Vec2(350.f, 100.f), plainTextFontSize, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), creditsFont, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), creditsFont, Rgba8::WHITE);

		// Activatable Buttons
		float playButtonScreenCenterOffset = 80.f;
		AABB2 playBox = AABB2(screenCenter.x - playButtonScreenCenterOffset, screenCenter.y - playButtonScreenCenterOffset, screenCenter.x + playButtonScreenCenterOffset, screenCenter.y + playButtonScreenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(m_screenCamera, playBox, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "Play", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		float playButtonScreenXCenter = screenCenter.x;
		float playButtonScreenYCenter = screenCenter.y + 200.f;
		float playButtonXOffset = 600.f;
		float playButtonYOffset = 60.f;

		AABB2 titleBox = AABB2(playButtonScreenXCenter - playButtonXOffset, playButtonScreenYCenter - playButtonYOffset, playButtonScreenXCenter + playButtonXOffset, playButtonScreenYCenter + playButtonYOffset);
		ActivatableButton* titleButton = new ActivatableButton(m_screenCamera, titleBox, UIAction::NOTHING, m_bitmapFont, "Title", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(titleButton);
	}
	else if (uiID == UIGameHandlerID::LEVEL_SELECT)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, Stringf("[Current Level]: Whitebox"), Vec2(500.f, 700.f), plainTextFontSize, Rgba8(255, 255, 255, 128));
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press ESC to go to attract state", Vec2(452.f, 98.f), plainTextFontSize, Rgba8(127, 127, 127, 255));
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Press ESC to go to attract state", Vec2(450.f, 100.f), plainTextFontSize, Rgba8(255, 255, 255, 255));
		
		float playButtonScreenCenterOffset = 80.f;
		AABB2 playBox = AABB2(screenCenter.x - playButtonScreenCenterOffset, screenCenter.y - playButtonScreenCenterOffset, screenCenter.x + playButtonScreenCenterOffset, screenCenter.y + playButtonScreenCenterOffset);
		ActivatableButton* buttonToWhiteboxLevel = new ActivatableButton(m_screenCamera, playBox, UIAction::PLAY_WHITEBOX_LEVEL, m_bitmapFont, "Play", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToWhiteboxLevel);
	}
	else if (uiID == UIGameHandlerID::LEVEL_WHITEBOX)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "[Whitebox Testing: Pause by Pressing ESC]", Vec2(1200.f, 750.f), plainTextFontSize, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "[Crash by Pressing F1]", Vec2(1200.f, 720.f), plainTextFontSize, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "[Complete by Pressing F2]", Vec2(1200.f, 690.f), plainTextFontSize, Rgba8::WHITE);
	}
	else if (uiID == UIGameHandlerID::PAUSED_MENU)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Game Paused: Press ESC to go back to level selection", Vec2(350.f, 450.f), plainTextFontSize, Rgba8::WHITE);
	}
	else if (uiID == UIGameHandlerID::LEVEL_CRASH)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "You have crashed!: Press SPACE to retry or ESC to go back", Vec2(350.f, 450.f), plainTextFontSize, Rgba8::WHITE);

		float screenCenterOffset = 40.f;
		AABB2 backBoxLocation = AABB2(screenCenter.x * 0.75f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 0.75f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(m_screenCamera, backBoxLocation, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "Back", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		AABB2 retryBoxLocation = AABB2(screenCenter.x * 1.25f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 1.25f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToRetry = new ActivatableButton(m_screenCamera, retryBoxLocation, UIAction::RESTART_LEVEL, m_bitmapFont, "Retry", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToRetry);
	}
	else if (uiID == UIGameHandlerID::LEVEL_COMPLETE)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "[LEVEL COMPLETE!]: Press ESC to go back to go back to the Level Selection Menu", Vec2(250.f, 450.f), plainTextFontSize, Rgba8::WHITE);

		float screenCenterOffset = 40.f;
		AABB2 boxLocation = AABB2(screenCenter.x - screenCenterOffset, screenCenter.y - screenCenterOffset, screenCenter.x + screenCenterOffset, screenCenter.y + screenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(m_screenCamera, boxLocation, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "Back", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);
	}
}

//-----------------------------------------------------------------------------------------------
void UIHandler::StartupCameraUI()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//------------------------------------------------------------------------------------------------
void UIHandler::SetUI(UIGameHandlerID gameHandlerID)
{
	switch (gameHandlerID)
	{
		case		UIGameHandlerID::MAIN_MENU:					m_navigationUI = UIGameHandlerID::MAIN_MENU;			break;
		case		UIGameHandlerID::LEVEL_SELECT:				m_navigationUI = UIGameHandlerID::LEVEL_SELECT;			break;
		case		UIGameHandlerID::LEVEL_WHITEBOX:			m_navigationUI = UIGameHandlerID::LEVEL_WHITEBOX;		break;
		case		UIGameHandlerID::PAUSED_MENU:				m_navigationUI = UIGameHandlerID::PAUSED_MENU;			break;
		case		UIGameHandlerID::LEVEL_CRASH:				m_navigationUI = UIGameHandlerID::LEVEL_CRASH;			break;
		case		UIGameHandlerID::LEVEL_COMPLETE:			m_navigationUI = UIGameHandlerID::LEVEL_COMPLETE;		break;
		default:	ERROR_AND_DIE(Stringf("Invalid UI Number : %i", gameHandlerID));
	}
}

//-----------------------------------------------------------------------------------------------
UIAction UIHandler::Update(UIGameHandlerID& gameState, float deltaSeconds)
{
	UNUSED(deltaSeconds);
	for (ActivatableButton* button : m_uiElements.at((size_t)gameState).m_uiButtons)
	{
		UIAction action = button->Update();

		if (action != UIAction::NONE)
		{
			return action;
		}
	}

	return UIAction::NONE;
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render(UIGameHandlerID currentState) const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);

	std::vector<Vertex> textVerts = m_uiElements.at((size_t)currentState).m_uiPlainTextVerts;
	std::vector<ActivatableButton*> buttonVerts = m_uiElements.at((size_t)currentState).m_uiButtons;

	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());

	for (ActivatableButton* button : buttonVerts)
	{
		button->Render();
	}

	if (currentState == UIGameHandlerID::LEVEL_WHITEBOX)
	{
		if (m_owner->m_canRenderDebugInfo)
		{
			RenderGDCoordsUI();

			std::vector<Vertex> verts;
			Vec2 basisNormal = g_app->m_game->m_player->m_orientedHitbox.m_iBasisNormal;
			m_bitmapFont->AddVertsForText2D(verts, Stringf("Orientation Basis: %.2f, %.2f", basisNormal.x, basisNormal.y), Vec2(10.f, 200.f), 15.f, Rgba8::WHITE);
			m_bitmapFont->AddVertsForText2D(verts, Stringf("Orientation Basis Degrees : %.1f", Atan2Degrees(basisNormal.y, basisNormal.x)), Vec2(10.f, 220.f), 15.f, Rgba8::WHITE);

			g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
			g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
			g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
		}

		Render_PlayerProgression();
	}

	if (currentState == UIGameHandlerID::LEVEL_CRASH)
	{
		Player*& player = m_owner->m_player;
		if (!player) return;
		
		std::vector<Vertex> verts;
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Progress Percentage: %.2f", player->m_playerProgressPercentage), Vec2(350.f, 420.f), 16.f, Rgba8::WHITE);
		g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::RenderGDCoordsUI() const
{
	float screenPadding = 10.f;
	float fontSize = 16.f;

	Player*& player = m_owner->m_player;
	if (!player)	return;

	std::vector<Vertex> verts; 
	Vec2 cubeCurrentGDCoords = Vec2(player->m_cubeCurrentPosition.x, player->m_cubeCurrentPosition.y);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("FPS: %.2f", 1.f / g_app->m_game->m_gameClock.GetDeltaSeconds()), Vec2(screenPadding, 190.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cube position: (%.0f, %.0f)]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 130.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[On Ground: %s]", player->m_isGrounded ? "TRUE" : "FALSE"), Vec2(screenPadding, 100.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Flip Gravity: %s]", player->m_isGravityReversed ? "TRUE" : "FALSE"), Vec2(screenPadding, 70.f), fontSize);
	// m_bitmapFont->AddVertsForText2D(verts, Stringf("[Can Activate Orb On Click]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 40), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Collided with Object Once: %s]", player->m_isAlive ? "No" : "Yes"), Vec2(screenPadding, screenPadding), fontSize);
	
	AABB2 screenBox = AABB2(Vec2::ZERO, m_screenCamera->GetOrthoTopRight());
	Vec2 mouseCursorPos = g_engine->m_window->GetNormalizedMouseUV();
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cursor Player GD Coords: %.0f, %.0f", screenBox.GetPointAtUV(mouseCursorPos).x + player->m_cubeCurrentPosition.x, screenBox.GetPointAtUV(mouseCursorPos).y), Vec2(screenPadding, 750.f), fontSize);

	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_PlayerProgression() const
{
	Player*& player = m_owner->m_player;
	if (!player)	return;
	
	std::vector<Vertex> verts;
	float fontSize = 10.f;
	m_bitmapFont->AddVertsForText2D(verts, Stringf("Progress: %.2f", player->m_playerProgressPercentage), Vec2(740.f, 790.f), fontSize);
	
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
UIScreen& UIHandler::GetUIElementID(UIGameHandlerID screenID)
{
	return m_uiElements[(int)screenID];
}

//-----------------------------------------------------------------------------------------------
UIScreen const& UIHandler::GetUIElementID(UIGameHandlerID screenID) const
{
	return m_uiElements[(int)screenID];
}