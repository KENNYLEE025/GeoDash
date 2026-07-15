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

class Player;
class LevelHandler;
class AudioHandler;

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

	// Update Functions
	void			Update();
	void			Update_MenuState();
	void			Update_LevelSelectState();
	void			Update_InGameState(float deltaSeconds);
	void			Update_PausedGameState();
	void			Update_LevelCompleteState();
	void			Update_LevelCrashState();
	void			Update_OnEventGoToUIAction(UIAction action);
	void			ChangeGameState(UIGameHandlerID gameStateID);
	void			HandlePlayerCrashAudio();
	void			HandleLevelCompleteAudio();

	// Render Functions
	void			Render() const;
	void			RenderUI() const;
	void			Render_AttractMode() const;
	void			Render_WhiteboxLevel() const;
	void			RenderGrid() const;
	void			RenderGround() const;

	void			ResetGameplayStatsOnLevel();

public:
	Camera*						m_screenCamera										= nullptr;

	Clock						m_gameClock;

	UIGameHandlerID				m_gameState											= UIGameHandlerID::MAIN_MENU;

	SoundID						m_menuMusicLoop										= MISSING_SOUND_ID;
	SoundID						m_gameMusicLoop										= MISSING_SOUND_ID;

	SoundPlaybackID				m_musicChannel										= MISSING_SOUND_ID;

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

private:
	float m_playerCrashBufferSeconds = 0.5f;	// How many seconds should elapse until LEVEL_CRASH activates
	bool m_hasHandledPlayerCrashAudio = false;
	bool m_hasHandledLevelCompleteAudio = false;
};