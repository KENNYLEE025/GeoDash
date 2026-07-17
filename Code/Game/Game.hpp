#pragma once

#include "Game/GameCommon.hpp"
#include "Game/GDObject.hpp"
#include "Game/AudioHandler.hpp"
#include "Game/LevelHandler.hpp"
#include "Game/Player.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Game/UIHandler.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/OBJUtils.hpp"

//-----------------------------------------------------------------------------------------------
class Player;
class LevelHandler;
class AudioHandler;

//-----------------------------------------------------------------------------------------------
constexpr float PLAYER_CAMERA_X = 475.f;
constexpr float PLAYER_CAMERA_Y = 475.f * 0.5f;

//-----------------------------------------------------------------------------------------------
struct GameplayStatsOnLevel
{
	int m_attemptCount = 0;
	int m_jumpCount = 0;
	float m_levelTimer = 0.f;
};

//-----------------------------------------------------------------------------------------------
class Game
{
public:
	Game();
	~Game();

	void			Startup();
	void			StartMusicLoop();

	void			CreatePlayer();
	void			CreateLevelsAndObjects();

	void			DeletePlayer();
	void			DeleteLevelsAndObjects();
	
	// Initialization Variables
	void			InitializeAudio();
	void			InitializeCameras();
	void			InitializeUIHandler();
	void			InitializeLevelGrid();
	void			InitializeFonts();

	// Shutdown Functions
	void			Shutdown();
	void			ShutdownAudio();
	void			ShutdownCameras();

	// Update Functions - Live
	void			Update();
	void			Update_MenuStateInput();
	void			Update_MainMenuSettingsInput();
	void			Update_LevelSelectStateInput();
	void			Update_HowToPlayInput();
	void			Update_InGameStateInput(float deltaSeconds);
	void			Update_PausedGameStateInput();
	void			Update_LevelCompleteStateInput();
	void			Update_LevelCrashStateInput();
	void			Update_OnEventGoToUIAction(UIAction action);
	void			ChangeGameState(UIGameHandlerID gameStateID);
	void			HandlePlayerCrashAudio();
	void			HandleLevelCompleteAudio();
	
	// Update - On DevConsole::OPEN_FULL
	void			Update_OnConsoleOpenFull();

	// ImGUI Info - MegaHack v6 / Eclipse Mod -like Interface
	void			Update_ImGUI(float deltaSeconds);
	void			Update_ImGUI_LevelDebugInfo();
	void			Update_ImGUI_PlayerInfo();

	// Render Functions
	void			Render() const;
	void			RenderUI() const;
	void			Render_AttractMode() const;
	void			Render_WhiteboxLevel() const;
	void			RenderGrid() const;
	void			RenderGround() const;


	// Helper Functions
	void			ResetGameplayStatsOnLevel();

public:
	Camera*						m_screenCamera										= nullptr;
	UIGameHandlerID				m_gameState											= UIGameHandlerID::MAIN_MENU;
	Clock						m_gameClock;

	SoundPlaybackID				m_musicChannel										= MISSING_SOUND_ID;
	SoundID						m_menuMusicLoop										= MISSING_SOUND_ID;
	SoundID						m_gameMusicLoop										= MISSING_SOUND_ID;

	BitmapFont*					m_bitmapFont = nullptr;
	Player*						m_player = nullptr;
	UIHandler*					m_uiHandler = nullptr;
	std::vector<LevelHandler*>	m_levelHandler;
	AudioHandler*				m_audioHandler = nullptr;

	std::vector<Vertex>			m_gridVerts;

	bool						m_canRenderGrid = false;
	bool						m_canRenderDebugInfo = true;

	OBJUtils					m_objUtils;
	std::vector<VertexPCUTBN>	m_modelVerts;
	std::vector<unsigned int>	m_modelIndexes;

	LevelSelection				m_levelSelection = LevelSelection::FIRST_LEVEL;
	GameplayStatsOnLevel		m_gameplayStatsOnLevel;

	bool						m_isImGUIEnabled = false;
	bool						m_canShowImGUI = false;

	bool						m_musicVolume = 1.f;
	bool						m_soundEffectVolume = 1.f;

private:
	float						m_playerCrashBufferSeconds = 0.5f;	// How many seconds should elapse until LEVEL_CRASH activates
	bool						m_hasHandledPlayerCrashAudio = false;
	bool						m_hasHandledLevelCompleteAudio = false;
};