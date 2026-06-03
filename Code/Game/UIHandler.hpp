#pragma once

#include "Game/GameHandlerID.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
enum NavigationUI
{
	MAIN_MENU = 0,
	LEVEL_SELECT = 1,
	LEVEL_WHITEBOX = 2,
	PAUSED_MENU = 3,
};

//-----------------------------------------------------------------------------------------------
class UIHandler
{
public:
	UIHandler();
	UIHandler(Camera* screenCamera);
	~UIHandler();

	void StartupCameraUI();

	void CreateVertsForMainMenu();
	void CreateVertsForLevelSelection();
	void CreateVertsForWhiteboxLevel();
	void CreateVertsForPausedMenu();

	void SetUI(GameHandlerID gameHandlerID);

	int GetCurrentUINumber() const;

	void Update(float deltaSeconds);
	
	void Render() const;
	void Render_MainMenu() const;
	void Render_LevelSelection() const;
	void Render_WhiteboxLevel() const;
	void Render_PausedMenu() const;

public:
	std::vector<Vertex> m_mainMenuVerts;
	std::vector<Vertex> m_levelSelectionVerts;
	std::vector<Vertex> m_whiteboxLevelVerts;
	std::vector<Vertex> m_pausedMenuVerts;
	
	NavigationUI m_navigationUI;
	Camera* m_screenCamera;
};