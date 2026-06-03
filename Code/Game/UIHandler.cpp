#include "UIHandler.hpp"

#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-----------------------------------------------------------------------------------------------
UIHandler::UIHandler()
{
	StartupCameraUI();

	CreateVertsForMainMenu();
	CreateVertsForLevelSelection();
}

UIHandler::UIHandler(Camera* screenCamera)
{
	m_screenCamera = screenCamera;
	CreateVertsForMainMenu();
	CreateVertsForLevelSelection();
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
void UIHandler::CreateVertsForMainMenu()
{
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Attract screen for Protogame2D", Vec2(504.f, 596.f), 32.f, Rgba8(127, 127, 0, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Attract screen for Protogame2D", Vec2(500.f, 600.f), 32.f, Rgba8(255, 255, 0, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Press START or SPACEBAR to enter game state", Vec2(352.f, 198.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Press START or SPACEBAR to enter game state", Vec2(350.f, 200.f), 32.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Press ESC to close game state", Vec2(352.f, 98.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_mainMenuVerts, "Press ESC to close game state", Vec2(350.f, 100.f), 32.f, Rgba8(255, 255, 255, 255));
}

//------------------------------------------------------------------------------------------------
void UIHandler::CreateVertsForLevelSelection()
{
	AddVertsForTextTriangles2D(m_levelSelectionVerts, Stringf("This is the game screen for Protogame2D"), Vec2(550.f, 700.f), 32.f, Rgba8(255, 255, 255, 128));
	AddVertsForTextTriangles2D(m_levelSelectionVerts, "Press ESC to go to attract state", Vec2(352.f, 98.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_levelSelectionVerts, "Press ESC to go to attract state", Vec2(350.f, 100.f), 32.f, Rgba8(255, 255, 255, 255));
	
}

//------------------------------------------------------------------------------------------------
void UIHandler::SetUI(GameHandlerID gameHandlerID)
{
	switch (gameHandlerID)
	{
		case		GameHandlerID::MAIN_MENU:			m_navigationUI = MAIN;				break;
		case		GameHandlerID::LEVEL_SELECT:		m_navigationUI = LEVEL_SELECTION;	break;
		case		GameHandlerID::LEVEL_WHITEBOX:	m_navigationUI = LEVEL_WHITEBOX;	break;
		case		GameHandlerID::PAUSED_MENU:		m_navigationUI = PAUSE_MENU;		break;
		default:	ERROR_AND_DIE(Stringf("Invalid UI Number : %i", gameHandlerID));
	}
}

//-----------------------------------------------------------------------------------------------
int UIHandler::GetCurrentUINumber() const
{
	return m_navigationUI;
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render() const 
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	switch (m_navigationUI)
	{
	case NavigationUI::MAIN:			Render_MainMenu();	break;
	case NavigationUI::LEVEL_SELECTION: Render_LevelSelection(); break;

	}
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_MainMenu() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_mainMenuVerts.size(), m_mainMenuVerts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_LevelSelection() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_levelSelectionVerts.size(), m_levelSelectionVerts.data());
}


