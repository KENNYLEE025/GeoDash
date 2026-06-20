#include "Game/Game.hpp"

#include "Game/App.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"

//-------------------------------------------------------------------------
Game::Game()
	: m_gameClock(Clock::GetSystemClock())
{
	Startup();
}

//-------------------------------------------------------------------------
Game::~Game()
{
	ShutdownAudio();
	ShutdownCameras();
}

//-------------------------------------------------------------------------
void Game::Startup()
{
	InitializeFonts();
	InitializeSounds();
	InitializeCameras();
	InitializeUIHandler();
	InitializeLevelGrid();
}

//-------------------------------------------------------------------------
void Game::Shutdown()
{

}

//-------------------------------------------------------------------------
void Game::CreatePlayer()
{
	if (!m_player)
	{
		m_player = new Player(this);
	}
}

//-------------------------------------------------------------------------
void Game::DeletePlayer()
{
	if (m_player)
	{
		delete m_player;
		m_player = nullptr;
	}
}

//-------------------------------------------------------------------------
void Game::CreateObjects()
{
	if (!m_gdObjects.empty())
	{
		for (GDObject* object : m_gdObjects)
		{
			delete object;
			object = nullptr;
		}
	}

	m_gdObjects.clear();

	m_gdObjects.push_back(new GDObject());
	m_gdObjects.push_back(new GDObject(999, Vec2(600.f, 15.f), Rgba8::LIME));
	m_gdObjects.push_back(new GDObject(1, Vec2(790.f, 15.f), Rgba8::CYAN));
	m_gdObjects.push_back(new GDObject(1, Vec2(760.f, 15.f), Rgba8::CYAN));
	m_gdObjects.push_back(new GDObject(1, Vec2(730.f, 15.f), Rgba8::CYAN));
	m_gdObjects.push_back(new GDObject(1, Vec2(550.f, 30.f), Rgba8::CYAN));
	m_gdObjects.push_back(new GDObject(1, Vec2(350.f, 45.f), Rgba8::CYAN));

}

//-------------------------------------------------------------------------
void Game::DeleteObjects()
{
	if (!m_gdObjects.empty())
	{
		for (GDObject* object : m_gdObjects)
		{
			delete object;
			object = nullptr;
		}
	}
	m_gdObjects.clear();
}

//-------------------------------------------------------------------------
void Game::InitializeCameras()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//-------------------------------------------------------------------------
void Game::InitializeUIHandler()
{
	m_uiHandler = new UIHandler(this, m_screenCamera, m_bitmapFont);
	ChangeGameState(UIGameHandlerID::MAIN_MENU);
}

//-------------------------------------------------------------------------
void Game::InitializeLevelGrid()
{
	float lineThickness = 0.1f;
	float gridSpacing = 30.f;			// 1 Tile Unit = 30 GD Units
	float maxHeight = 3000.f;
	
	for (int tileCountX = 0; tileCountX < 300; tileCountX++)
	{
		Vec2 gridLineMin = Vec2((int)tileCountX * gridSpacing, 0.f);
		Vec2 gridLineMax = Vec2((int)tileCountX * gridSpacing, maxHeight);
		AddVertsForLineSegment2D(m_gridVerts, gridLineMin, gridLineMax, lineThickness, Rgba8::GRAY);
	}

	for (int tileCountY = 0; tileCountY < 300; tileCountY++)
	{
		Vec2 gridLineMin = Vec2(0.f, (int)tileCountY * gridSpacing);
		Vec2 gridLineMax = Vec2(maxHeight, (int)tileCountY * gridSpacing);
		AddVertsForLineSegment2D(m_gridVerts, gridLineMin, gridLineMax, lineThickness, Rgba8::GRAY);
	}
}

//-------------------------------------------------------------------------
void Game::InitializeFonts()
{
	m_bitmapFont = g_engine->m_renderer->CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");
}

//-------------------------------------------------------------------------
void Game::InitializeSounds()
{
	
}

//-------------------------------------------------------------------------
void Game::ShutdownAudio()
{
	if (m_musicChannel != MISSING_SOUND_ID)
	{
		g_engine->m_audio->StopSound(m_musicChannel);
	}
}

//-------------------------------------------------------------------------
void Game::ShutdownCameras()
{
	delete m_screenCamera;
	m_screenCamera = nullptr;
}

//-------------------------------------------------------------------------
void Game::Update()
{
	float deltaSeconds = (float)m_gameClock.GetDeltaSeconds();

	UIAction action = m_uiHandler->Update(m_gameState, deltaSeconds);
	Update_OnEventGoToUIAction(action);

	if (m_gameState == UIGameHandlerID::MAIN_MENU)
	{
		Update_MenuState();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_SELECT)
	{
		Update_LevelSelectState();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_WHITEBOX)
	{
		if (!m_player)
		{
			CreatePlayer();
		}
		if (m_gdObjects.empty())
		{
			CreateObjects();
		}

		m_player->Update(deltaSeconds);

		if (!m_player->m_isAlive && m_player->m_crashTimerElapsedSeconds > m_playerCrashBufferSeconds)
		{
			Update_OnEventGoToUIAction(UIAction::CRASH_PLAYER);
		}

		for (GDObject* object : m_gdObjects)
		{
			CheckPlayerVsObjectsCollision(m_player, object);
		}

		Update_LevelWhiteboxState(deltaSeconds);
	}
	else if (m_gameState == UIGameHandlerID::PAUSED_MENU)
	{
		Update_PausedGameState();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_COMPLETE)
	{
		Update_LevelCompleteState();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_CRASH)
	{
		Update_LevelCrashState();
	}
}

//-------------------------------------------------------------------------
void Game::ChangeGameState(UIGameHandlerID gameStateID)
{
	m_gameState = gameStateID;
	m_uiHandler->SetUI(gameStateID);
}

//-------------------------------------------------------------------------
void Game::Update_MenuState()
{
	if (g_engine->m_input->wasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		ChangeGameState(UIGameHandlerID::LEVEL_SELECT);
	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))	
	{
		g_app->m_isQuitting = true;
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelSelectState()
{
	if (g_engine->m_input->wasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::PLAY_WHITEBOX_LEVEL);
	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_MAIN_MENU);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelWhiteboxState(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	if (g_engine->m_input->wasKeyJustPressed('G'))
	{
		m_canRenderGrid = !m_canRenderGrid;
	}

	if (m_player && m_player->m_isLevelComplete)
	{
		Update_OnEventGoToUIAction(UIAction::COMPLETE_LEVEL);
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::PAUSE_GAME);
	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F1))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_F1);
		Update_OnEventGoToUIAction(UIAction::CRASH_PLAYER);
	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F2))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_F2);
		Update_OnEventGoToUIAction(UIAction::COMPLETE_LEVEL);
	}
}

//-------------------------------------------------------------------------
void Game::Update_PausedGameState()
{
	if (g_engine->m_input->wasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::RESUME_GAME);
	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_LEVEL_SELECT);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelCompleteState()
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC) || g_engine->m_input->wasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::GOTO_LEVEL_SELECT);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelCrashState()
{
	if (g_engine->m_input->wasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::RESTART_LEVEL);

	}
	else if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_LEVEL_SELECT);
	}
}

//-------------------------------------------------------------------------
void Game::Update_OnEventGoToUIAction(UIAction action)
{
	switch (action)
	{
		case UIAction::NONE:		
			break;

		case UIAction::GOTO_MAIN_MENU:
			ChangeGameState(UIGameHandlerID::MAIN_MENU);
			break;

		case UIAction::GOTO_LEVEL_SELECT:
			DeletePlayer();
			DeleteObjects();
			ChangeGameState(UIGameHandlerID::LEVEL_SELECT);
			break;

		case UIAction::PLAY_WHITEBOX_LEVEL:
			CreateObjects();
			CreatePlayer();
			ChangeGameState(UIGameHandlerID::LEVEL_WHITEBOX);
			break;

		case UIAction::PAUSE_GAME:
			ChangeGameState(UIGameHandlerID::PAUSED_MENU);
			break;

		case UIAction::RESUME_GAME:
			ChangeGameState(UIGameHandlerID::LEVEL_WHITEBOX);
			break;

		case UIAction::CRASH_PLAYER:
			ChangeGameState(UIGameHandlerID::LEVEL_CRASH);
			break;

		case UIAction::RESTART_LEVEL:	// TODO: Reset object states
			DeletePlayer();
			CreatePlayer();
			ChangeGameState(UIGameHandlerID::LEVEL_WHITEBOX);
			break;

		case UIAction::COMPLETE_LEVEL:
			ChangeGameState(UIGameHandlerID::LEVEL_COMPLETE);
			break;

		default:
			ERROR_RECOVERABLE("UI Action not handled for this button");
	}
}

//-------------------------------------------------------------------------
void Game::CheckPlayerVsObjectsCollision(Player* player, GDObject* object)
{
	if (!player) return;
	if (!object) return;


	AABB2 playerHitbox = m_player->GetPlayerBoundsFromPosition(m_player->m_cubeCurrentPosition);
	AABB2 objectHitbox = object->m_hitbox;

	if (!DoAABBsOverlap2D(playerHitbox, objectHitbox))
	{
		return;
	}

	if (object->m_objectID == 999)
	{
		m_player->m_isLevelComplete = true;
	}
	if (object->m_objectID == 216)
	{
  		m_player->m_isAlive = false;
	}
	if (object->m_objectID == 1)
	{
		m_player->OnEvent_CubePlatformCollision(object);
	}
}

//-------------------------------------------------------------------------
void Game::Render() const
{
	if (m_gameState == UIGameHandlerID::MAIN_MENU)
	{
		Render_AttractMode();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_SELECT)
	{

	}
	else if (m_gameState == UIGameHandlerID::LEVEL_WHITEBOX)
	{
		Render_WhiteboxLevel();
	}

	RenderUI();
}

//-------------------------------------------------------------------------
void Game::StartMusicLoop()
{
	m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop);
}

//-------------------------------------------------------------------------
void Game::RenderUI() const
{
	m_uiHandler->Render(m_gameState);
}

//-------------------------------------------------------------------------
void Game::Render_AttractMode() const
{
	
}

//-------------------------------------------------------------------------
void Game::Render_WhiteboxLevel() const
{
	if (!m_player)	return;

	g_engine->m_renderer->BeginCamera(*m_player->m_playerViewCamera);
	
	if (m_canRenderGrid)
	{
		RenderGrid();
	}

	if (!m_gdObjects.empty())
	{
		for (GDObject* object : m_gdObjects)
		{
			object->Render();
		}
	}
	
	
	m_player->Render();

	g_engine->m_renderer->EndCamera(*m_player->m_playerViewCamera);
}

//-------------------------------------------------------------------------
void Game::RenderGrid() const
{
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_gridVerts.size(), m_gridVerts.data());
}