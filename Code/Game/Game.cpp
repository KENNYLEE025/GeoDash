#include "Game/Game.hpp"

#include "Game/App.hpp"
#include "Game/SpriteProperties.hpp"
#include "Game/AudioProperties.hpp"
#include "Game/ButtonImageProperties.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "ThirdParty/ImGui/imgui.h"

//-------------------------------------------------------------------------
Game::Game()
	: m_gameClock(Clock::GetSystemClock())
{
	Startup();

	if (g_engine->m_config.m_imguiConfig.m_isEnabled) m_canShowImGUI = false;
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
	InitializeCameras();

	SpriteProperties::InitializeSpriteProperties("Data/Definitions/SpriteProperties.xml");
	LevelProperties::InitializeLevelProperties("Data/Definitions/LevelProperties.xml");
	ButtonImageProperties::InitializeButtonImageProperties("Data/Definitions/MenuTextures.xml");
	AudioProperties::InitializeAudioProperties("Data/Definitions/AudioProperties.xml");

	InitializeAudio();
	InitializeUIHandler();
	InitializeLevelGrid();

	m_levelSelection = LevelSelection::FIRST_LEVEL;
}

//-------------------------------------------------------------------------
void Game::Shutdown()
{
	DeletePlayer();
	DeleteLevelsAndObjects();

	if (m_uiHandler)
	{
		delete m_uiHandler;
		m_uiHandler = nullptr;
	}
}

//-------------------------------------------------------------------------
void Game::CreatePlayer()
{
	if (!m_player)
	{
		m_player = new Player(this);
		m_hasHandledPlayerCrashAudio = false;
		m_hasHandledLevelCompleteAudio = false;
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
void Game::CreateLevelsAndObjects()
{
	DeleteLevelsAndObjects();

	std::string levelName = "Tutorial.gmd";
	LevelProperties* levelProperties = LevelProperties::GetByLevelName(levelName);
	GUARANTEE_OR_DIE(levelProperties != nullptr, Stringf("Could not find level source [%s]", levelName.c_str()));
	m_levelHandler.push_back(new LevelHandler(this, (int)LevelSelection::TUTORIAL, levelProperties));

	levelName = "Fire Aura.gmd";
	levelProperties = LevelProperties::GetByLevelName(levelName);
	GUARANTEE_OR_DIE(levelProperties != nullptr, Stringf("Could not find level source [%s]", levelName.c_str()));
	m_levelHandler.push_back(new LevelHandler(this, (int)LevelSelection::FIRE_AURA, levelProperties));

	levelName = "BaseAfterBase.gmd";
	levelProperties = LevelProperties::GetByLevelName(levelName);
	GUARANTEE_OR_DIE(levelProperties != nullptr, Stringf("Could not find level source [%s]", levelName.c_str()));
	m_levelHandler.push_back(new LevelHandler(this, (int)LevelSelection::BASE_AFTER_BASE, levelProperties));
	
	levelName = "CantLetGo.gmd";
	levelProperties = LevelProperties::GetByLevelName(levelName);
	GUARANTEE_OR_DIE(levelProperties != nullptr, Stringf("Could not find level source [%s]", levelName.c_str()));
	m_levelHandler.push_back(new LevelHandler(this, (int)LevelSelection::CANT_LET_GO, levelProperties));

	levelName = "Test.gmd";
	levelProperties = LevelProperties::GetByLevelName(levelName);
	GUARANTEE_OR_DIE(levelProperties != nullptr, Stringf("Could not find level source [%s]", levelName.c_str()));
	m_levelHandler.push_back(new LevelHandler(this, (int)LevelSelection::TEST_LEVEL, levelProperties));
}

//-------------------------------------------------------------------------
void Game::DeleteLevelsAndObjects()
{
	for (LevelHandler* levelInHandler : m_levelHandler)
	{
		delete levelInHandler;
		levelInHandler = nullptr;
	}
	m_levelHandler.clear();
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
	float maxWidth = 100000.f;
	
	for (int tileCountX = 0; tileCountX < 1000; tileCountX++)
	{
		Vec2 gridLineMin = Vec2((int)tileCountX * gridSpacing, 0.f);
		Vec2 gridLineMax = Vec2((int)tileCountX * gridSpacing, maxHeight);
		AddVertsForLineSegment2D(m_gridVerts, gridLineMin, gridLineMax, lineThickness, Rgba8::GRAY);
	}

	for (int tileCountY = 0; tileCountY < 1000; tileCountY++)
	{
		Vec2 gridLineMin = Vec2(0.f, (int)tileCountY * gridSpacing);
		Vec2 gridLineMax = Vec2(maxWidth, (int)tileCountY * gridSpacing);
		AddVertsForLineSegment2D(m_gridVerts, gridLineMin, gridLineMax, lineThickness, Rgba8::GRAY);
	}
}

//-------------------------------------------------------------------------
void Game::InitializeFonts()
{
	m_bitmapFont = g_engine->m_renderer->CreateOrGetBitmapFont("Data/Fonts/PusabFixedFont");
}

//-------------------------------------------------------------------------
void Game::InitializeAudio()
{
	GUARANTEE_OR_DIE(m_audioHandler == nullptr, "Game audio handler was initialized more than once");
	
	m_audioHandler = new AudioHandler(this);
	m_audioHandler->StartDefaultAudio();
}

//-------------------------------------------------------------------------
void Game::ShutdownAudio()
{
	if (m_audioHandler)
	{
		delete m_audioHandler;
		m_audioHandler = nullptr;
	}

	AudioProperties::ShutdownAudioProperties();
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

	// Update GameState
	if (m_gameState == UIGameHandlerID::MAIN_MENU)
	{
		Update_MenuStateInput();
	}
	else if (m_gameState == UIGameHandlerID::MAIN_SETTINGS)
	{
		Update_MainMenuSettingsInput();
	}
	else if (m_gameState == UIGameHandlerID::HOW_TO_PLAY)
	{
		Update_HowToPlayInput();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_SELECT)
	{
		Update_LevelSelectStateInput();
	}
	else if (m_gameState == UIGameHandlerID::PLAYING_LEVEL)
	{
		if (!m_player)								CreatePlayer();
		if (!m_levelHandler[(int)m_levelSelection])	CreateLevelsAndObjects();
		if (m_player)								m_player->Update(deltaSeconds);
		if (!m_player->m_isAlive)					HandlePlayerCrashAudio();
		if (m_player->m_isLevelComplete)			HandleLevelCompleteAudio();
		if (m_levelHandler[(int)m_levelSelection])	m_levelHandler[(int)m_levelSelection]->Update(deltaSeconds);

		if (!m_player->m_isAlive && m_player->m_crashTimerElapsedSeconds > m_playerCrashBufferSeconds)
		{
			Update_OnEventGoToUIAction(UIAction::CRASH_PLAYER);
		}

		Update_InGameStateInput(deltaSeconds);
	}
	else if (m_gameState == UIGameHandlerID::PAUSED_MENU)
	{
		Update_PausedGameStateInput();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_COMPLETE)
	{
		Update_LevelCompleteStateInput();
	}
	else if (m_gameState == UIGameHandlerID::LEVEL_CRASH)
	{
		Update_LevelCrashStateInput();
	}

	if (m_canShowImGUI)	Update_ImGUI(deltaSeconds);

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_TAB))
	{
		m_canShowImGUI = !m_canShowImGUI;
	}
}

//-------------------------------------------------------------------------
void Game::ChangeGameState(UIGameHandlerID gameStateID)
{
	m_gameState = gameStateID;
	m_uiHandler->SetUI(gameStateID);
	if (m_audioHandler)		m_audioHandler->ChangeAudioState(gameStateID);
}

//-------------------------------------------------------------------------
void Game::HandlePlayerCrashAudio()
{
	if (m_hasHandledPlayerCrashAudio)	return;

	m_hasHandledPlayerCrashAudio = true;
	if (m_audioHandler)
	{
		m_audioHandler->OnEvent_PlayerCrash();
	}
}

//-------------------------------------------------------------------------
void Game::HandleLevelCompleteAudio()
{
	if (m_hasHandledLevelCompleteAudio)	return;

	m_hasHandledLevelCompleteAudio = true;
	if (m_audioHandler)
	{
		m_audioHandler->OnEvent_PlayerComplete();
	}
}

//-------------------------------------------------------------------------
void Game::Update_OnConsoleOpenFull()
{
	if (!m_audioHandler || m_gameState != UIGameHandlerID::PLAYING_LEVEL)	return;
	
	if (g_engine->m_console->GetMode() == OPEN_FULL)
	{
		m_audioHandler->PauseMusic();
	}
	if (g_engine->m_console->GetMode() == HIDDEN)
	{
		m_audioHandler->ResumeMusic();
	}
}

//-------------------------------------------------------------------------
void Game::Update_ImGUI(float deltaSeconds)
{
	UNUSED(deltaSeconds);
	ImGui::Begin("Test");
	ImGui::Text("Hello World");
	ImGui::End();	

	Update_ImGUI_LevelDebugInfo();
	Update_ImGUI_PlayerInfo();
}

//-------------------------------------------------------------------------
void Game::Update_ImGUI_LevelDebugInfo()
{
	ImGui::Begin("Level Information");
	ImGui::Text(Stringf("Level Name       : %s",		!m_player ? "N/A"	: m_levelHandler[(int)m_levelSelection]->m_levelProperties->m_source.c_str()).c_str());
	ImGui::Text(Stringf("Level Info       : %s",		!m_player ? "N/A"	: std::to_string(m_levelHandler[(int)m_levelSelection]->m_levelID).c_str()).c_str());
	ImGui::Text(Stringf("Object Count     : %s",		!m_player ? "N/A"	: std::to_string(m_levelHandler[(int)m_levelSelection]->m_levelProperties->m_gdObjects.size()).c_str()).c_str());
	ImGui::Text(Stringf("Finish Position X: %.0f",	!m_player ? 0.f		: m_levelHandler[(int)m_levelSelection]->m_levelProperties->m_finishedPositionX).c_str());
	ImGui::Text("------------------------------");
	ImGui::Checkbox("Toggle Grid: ", &m_canRenderGrid);
	ImGui::End();
}

//-------------------------------------------------------------------------
void Game::Update_ImGUI_PlayerInfo()
{
	ImGui::Begin("Player Information");
	if (!m_player)
	{
		ImGui::End();
		return;
	}
	ImGui::Text("[F1]: Auto-Complete Level");
	ImGui::Text("[F2]: Crash Player");
	ImGui::Text("-------------------------");
	ImGui::Checkbox("Toggle Textures: ", &m_player->m_canToggleTexture);
	ImGui::Checkbox("Toggle Hitboxes: ", &m_player->m_canToggleHitboxes);
	ImGui::Checkbox("Toggle No Clip: ", &m_player->m_isInvincible);
	ImGui::Text("-------------------------");
	ImGui::Text(Stringf("Player Coords (X, Y): %.1f, %.1f", m_player->m_cubeCurrentPosition.x, m_player->m_cubeCurrentPosition.y).c_str());
	ImGui::Text(Stringf("On Ground           : %s", m_player->m_isGrounded ? "Yes" : "No").c_str());
	ImGui::Text(Stringf("Gravity             : %s", m_player->m_isGravityReversed ? "Up" : "Down").c_str());
	ImGui::End();
}

//-------------------------------------------------------------------------
void Game::Update_MenuStateInput()
{
	if (g_engine->m_input->WasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		ChangeGameState(UIGameHandlerID::LEVEL_SELECT);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))	
	{
		g_app->m_isQuitting = true;
	}
}

//-------------------------------------------------------------------------
void Game::Update_MainMenuSettingsInput()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		ChangeGameState(UIGameHandlerID::MAIN_MENU);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelSelectStateInput()
{
	if (g_engine->m_input->WasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::PLAY_LEVEL);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_MAIN_MENU);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_LEFTARROW))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_LEFTARROW);
		int firstLevelSelection = (int)LevelSelection::FIRST_LEVEL;
		int lastLevelSelection = (int)LevelSelection::LAST_LEVEL;
		int levelSelectionIndex = (int)m_levelSelection - 1;
		if (levelSelectionIndex < firstLevelSelection)
		{
			levelSelectionIndex = lastLevelSelection;
		}
		m_levelSelection = (LevelSelection)levelSelectionIndex;
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_RIGHTARROW))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_LEFTARROW);
		int firstLevelSelection = (int)LevelSelection::FIRST_LEVEL;
		int lastLevelSelection = (int)LevelSelection::LAST_LEVEL;
		int levelSelectionIndex = (int)m_levelSelection + 1;
		if (levelSelectionIndex > lastLevelSelection)
		{
			levelSelectionIndex = firstLevelSelection;
		}

		m_levelSelection = (LevelSelection)levelSelectionIndex;
	}
}

//-------------------------------------------------------------------------
void Game::Update_HowToPlayInput()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_MAIN_MENU);
	}
}

//-------------------------------------------------------------------------
void Game::Update_InGameStateInput(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	if (g_engine->m_input->WasKeyJustPressed('G'))
	{
		m_canRenderGrid = !m_canRenderGrid;
	}

	if (g_engine->m_console->GetMode() == DevConsoleMode::OPEN_FULL)
	{
		m_audioHandler->PauseMusic();
	}
	
	if (g_engine->m_console->GetMode() == DevConsoleMode::HIDDEN)
	{
		m_audioHandler->ResumeMusic();
	}

	if (m_player && m_player->m_isLevelComplete)
	{
		Update_OnEventGoToUIAction(UIAction::COMPLETE_LEVEL);
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::PAUSE_GAME);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F1))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_F1);
		Update_OnEventGoToUIAction(UIAction::CRASH_PLAYER);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F2))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_F2);
		Update_OnEventGoToUIAction(UIAction::COMPLETE_LEVEL);
	}
}

//-------------------------------------------------------------------------
void Game::Update_PausedGameStateInput()
{
	if (g_engine->m_input->WasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::RESUME_GAME);
	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		Update_OnEventGoToUIAction(UIAction::GOTO_LEVEL_SELECT);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelCompleteStateInput()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC) || g_engine->m_input->WasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::GOTO_LEVEL_SELECT);
	}
}

//-------------------------------------------------------------------------
void Game::Update_LevelCrashStateInput()
{
	if (g_engine->m_input->WasKeyJustPressed(' '))
	{
		g_engine->m_input->HandleKeyReleased(' ');
		Update_OnEventGoToUIAction(UIAction::RESTART_LEVEL);

	}
	else if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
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
		case UIAction::GOTO_MAIN_MENU:
		{
			ChangeGameState(UIGameHandlerID::MAIN_MENU);
			break;
		}
		case UIAction::GOTO_MAIN_SETTINGS:
		{
			ChangeGameState(UIGameHandlerID::MAIN_SETTINGS);
			break;
		}
		case UIAction::GOTO_HOW_TO_PLAY:
		{
			ChangeGameState(UIGameHandlerID::HOW_TO_PLAY);
			break;
		}
		case UIAction::GOTO_LEVEL_SELECT:
		{
			ResetGameplayStatsOnLevel();
			DeletePlayer();
			DeleteLevelsAndObjects();
			ChangeGameState(UIGameHandlerID::LEVEL_SELECT);
			break;
		}
		case UIAction::PLAY_LEVEL:
		{
			CreateLevelsAndObjects();
			CreatePlayer();
			m_player->m_canAutoScroll = m_levelSelection == LevelSelection::TEST_LEVEL ? false : true;
			ChangeGameState(UIGameHandlerID::PLAYING_LEVEL);
			break;
		}
		case UIAction::PAUSE_GAME:
		{
			ChangeGameState(UIGameHandlerID::PAUSED_MENU);
			break;
		}
		case UIAction::RESUME_GAME:
		{
			ChangeGameState(UIGameHandlerID::PLAYING_LEVEL);
			break;
		}
		case UIAction::CRASH_PLAYER:
		{
			ChangeGameState(UIGameHandlerID::LEVEL_CRASH);
			break;
		}
		case UIAction::RESTART_LEVEL:
		{
			bool canToggleHitboxes = m_player->m_canToggleHitboxes;
			bool canToggleTexture  = m_player->m_canToggleTexture;
			bool canNoClip			= m_player->m_isInvincible;
			DeletePlayer();
			DeleteLevelsAndObjects();
			CreateLevelsAndObjects();
			CreatePlayer();
			m_player->m_canToggleHitboxes = canToggleHitboxes;
			m_player->m_canToggleTexture = canToggleTexture;
			m_player->m_isInvincible = canNoClip;
			m_player->m_canAutoScroll = m_levelSelection == LevelSelection::TEST_LEVEL ? false : true;

			ChangeGameState(UIGameHandlerID::PLAYING_LEVEL);
			break;
		}
		case UIAction::COMPLETE_LEVEL:
		{
			ChangeGameState(UIGameHandlerID::LEVEL_COMPLETE);
			break;
		}
		case UIAction::NOTHING:
		{
			break;
		}
		default:
		{
			ERROR_RECOVERABLE("UI Action not handled for this button");
		}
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
	else if (m_gameState == UIGameHandlerID::PLAYING_LEVEL)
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
	if (!m_player) return;
	g_engine->m_renderer->ClearScreen(Rgba8::TEAL);

	g_engine->m_renderer->BeginCamera(*m_player->m_playerViewCamera);
	RenderGround();
	if (m_canRenderGrid)
	{
		RenderGrid();
	}

	int activeLevelSelection = (int)m_levelSelection;
	if (m_levelHandler[activeLevelSelection])
	{
		m_levelHandler[activeLevelSelection]->Render();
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

//-------------------------------------------------------------------------
void Game::RenderGround() const
{
	std::vector<Vertex> groundVerts;
	AddVertsForLineSegment2D(groundVerts, Vec2(0.f, -0.75f), Vec2(100000.f, -0.75f), 1.5f, Rgba8::WHITE);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)groundVerts.size(), groundVerts.data());
}

//-------------------------------------------------------------------------
void Game::ResetGameplayStatsOnLevel()
{
	m_gameplayStatsOnLevel.m_attemptCount = 0;
	m_gameplayStatsOnLevel.m_jumpCount = 0;
	m_gameplayStatsOnLevel.m_levelTimer = 0.f;
}