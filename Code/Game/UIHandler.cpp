#include "UIHandler.hpp"

#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"
#include "Player.hpp"
#include "App.hpp"


//-----------------------------------------------------------------------------------------------
UIHandler::UIHandler(Camera* screenCamera, BitmapFont* font)
	: m_bitmapFont(font)
{
 	m_screenCamera = screenCamera;
	CreateVertsForMainMenu();			
	CreateVertsForLevelSelection();
	CreateVertsForWhiteboxLevel();
	CreateVertsForPausedMenu();
	CreateVertsForLevelComplete();
	CreateVertsForLevelCrash();

	CreateActivatableButtonsForMainMenu();
}

//-----------------------------------------------------------------------------------------------
UIHandler::~UIHandler()
{
}

//-----------------------------------------------------------------------------------------------
void UIHandler::StartupCameraUI()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateActivatableButtonsForMainMenu()
{
	float screenCenterOffset = 40.f;
	Vec2 screenCenter = Vec2(m_screenCamera->GetOrthoTopRight().x * 0.5f, m_screenCamera->GetOrthoTopRight().y * 0.5f);
	AABB2 boxLocation = AABB2(screenCenter.x - screenCenterOffset, screenCenter.y - screenCenterOffset, screenCenter.x + screenCenterOffset, screenCenter.y + screenCenterOffset);
	ActivatableButton* button = new ActivatableButton(m_screenCamera, boxLocation, UIGameHandlerID::LEVEL_SELECT, m_bitmapFont, "Test", Rgba8::GRAY, Rgba8::WHITE);
	m_uiButtons.push_back(button);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForMainMenu()
{
	float fontSize = 16.f;
	float creditsFont = 12.f;

	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Attract screen for GeoDash", Vec2(504.f, 596.f), fontSize, Rgba8(127, 127, 0, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Attract screen for GeoDash", Vec2(500.f, 600.f), fontSize, Rgba8(255, 255, 0, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Press START or SPACEBAR to enter game state", Vec2(352.f, 198.f), fontSize, Rgba8(127, 127, 127, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Press START or SPACEBAR to enter game state", Vec2(350.f, 200.f), fontSize, Rgba8(255, 255, 255, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Press ESC to close game state", Vec2(352.f, 98.f), fontSize, Rgba8(127, 127, 127, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Press ESC to close game state", Vec2(350.f, 100.f), fontSize, Rgba8(255, 255, 255, 255));

	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), creditsFont, Rgba8(255, 255, 255, 255));
	m_bitmapFont->AddVertsForText2D(m_mainMenuVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), creditsFont, Rgba8(255, 255, 255, 255));
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForLevelSelection()
{
	float fontSize = 16.f;

	m_bitmapFont->AddVertsForText2D(m_levelSelectionVerts, Stringf("[Current Level]: Whitebox"), Vec2(500.f, 700.f), fontSize, Rgba8(255, 255, 255, 128));
	m_bitmapFont->AddVertsForText2D(m_levelSelectionVerts, "Press ESC to go to attract state", Vec2(452.f, 98.f), fontSize, Rgba8(127, 127, 127, 255));
	m_bitmapFont->AddVertsForText2D(m_levelSelectionVerts, "Press ESC to go to attract state", Vec2(450.f, 100.f), fontSize, Rgba8(255, 255, 255, 255));
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForWhiteboxLevel()
{
	float fontSize = 16.f;
	m_bitmapFont->AddVertsForText2D(m_whiteboxLevelVerts, "[Whitebox Testing: Pause by Pressing ESC]", Vec2(1200.f, 750.f), fontSize, Rgba8::WHITE);
	m_bitmapFont->AddVertsForText2D(m_whiteboxLevelVerts, "[Crash by Pressing F1]", Vec2(1200.f, 720.f), fontSize, Rgba8::WHITE);
	m_bitmapFont->AddVertsForText2D(m_whiteboxLevelVerts, "[Complete by Pressing F2]", Vec2(1200.f, 690.f), fontSize, Rgba8::WHITE);
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForPausedMenu()
{
	float fontSize = 16.f;
	m_bitmapFont->AddVertsForText2D(m_pausedMenuVerts, "Game Paused: Press ESC to go back to level selection", Vec2(350.f, 450.f), fontSize, Rgba8::WHITE);
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForLevelComplete()
{
	float fontSize = 16.f;
	m_bitmapFont->AddVertsForText2D(m_levelCompleteVerts, "[LEVEL COMPLETE!]: Press ESC to go back to go back to the Level Selection Menu", Vec2(350.f, 450.f), fontSize, Rgba8::WHITE);
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForLevelCrash()
{
	float fontSize = 16.f;
	m_bitmapFont->AddVertsForText2D(m_levelCrashVerts, "You have crashed!: Press SPACE to retry or ESC to go back", Vec2(350.f, 450.f), fontSize, Rgba8::WHITE);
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
UIGameHandlerID UIHandler::GetCurrentUINumber() const
{
	return m_navigationUI;
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Update(UIGameHandlerID& gameState, float deltaSeconds)
{
	UNUSED(deltaSeconds);
	for (ActivatableButton* button : m_uiButtons)
	{
		button->Update(m_navigationUI);
		gameState = m_navigationUI;
	}
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render() const 
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);

	switch (m_navigationUI)
	{
		case UIGameHandlerID::MAIN_MENU:		Render_MainMenu();			break;
		case UIGameHandlerID::LEVEL_SELECT:		Render_LevelSelection();	break;
		case UIGameHandlerID::LEVEL_WHITEBOX:	Render_WhiteboxLevel();		break;
		case UIGameHandlerID::PAUSED_MENU:		Render_PausedMenu();		break;
		case UIGameHandlerID::LEVEL_CRASH:		Render_LevelCrash();		break;
		case UIGameHandlerID::LEVEL_COMPLETE:	Render_LevelComplete();		break;
	}
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_MainMenu() const
{
	g_engine->m_renderer->DrawVertexArray((int)m_mainMenuVerts.size(), m_mainMenuVerts.data());
	
	for (ActivatableButton* button : m_uiButtons)
	{
		button->Render();
	}
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_LevelSelection() const
{
	g_engine->m_renderer->DrawVertexArray((int)m_levelSelectionVerts.size(), m_levelSelectionVerts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_WhiteboxLevel() const
{
	g_engine->m_renderer->DrawVertexArray((int)m_whiteboxLevelVerts.size(), m_whiteboxLevelVerts.data());

	RenderGDCoordsUI();
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_PausedMenu() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_pausedMenuVerts.size(), m_pausedMenuVerts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_LevelComplete() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_levelCompleteVerts.size(), m_levelCompleteVerts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_LevelCrash() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_levelCrashVerts.size(), m_levelCrashVerts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::RenderGDCoordsUI() const
{
	float screenPadding = 10.f;
	float fontSize = 16.f;

	std::vector<Vertex> verts; 
	Player*& player = g_app->m_game->m_player;
	Vec2 cubeCurrentGDCoords = Vec2(player->m_cubePosition.x, player->m_cubePosition.y);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cube position: (%.0f, %.0f)]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 130.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[On Ground: %s]", player->m_isGrounded ? "TRUE" : "FALSE"), Vec2(screenPadding, 100.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Flip Gravity: %s]", player->m_isGravityReversed ? "TRUE" : "FALSE"), Vec2(screenPadding, 70.f), fontSize);
	// m_bitmapFont->AddVertsForText2D(verts, Stringf("[Can Activate Orb On Click]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 40), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Collided with Object Once: %s]", player->m_isAlive ? "No" : "Yes"), Vec2(screenPadding, screenPadding), fontSize);

	AABB2 screenBox = AABB2(Vec2::ZERO, m_screenCamera->GetOrthoTopRight());
	Vec2 mouseCursorPos = g_engine->m_window->GetNormalizedMouseUV();
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cursor Screen Position Coords: %.0f, %.0f", screenBox.GetPointAtUV(mouseCursorPos).x, screenBox.GetPointAtUV(mouseCursorPos).y), Vec2(screenPadding, 770.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[WIP Cursor Player GD Coords: %.0f, %.0f", screenBox.GetPointAtUV(mouseCursorPos).x + player->m_cubePosition.x, screenBox.GetPointAtUV(mouseCursorPos).y), Vec2(screenPadding, 750.f), fontSize);

	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}