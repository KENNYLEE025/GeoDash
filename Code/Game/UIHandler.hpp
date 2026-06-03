#pragma once

#include "Game/GameHandlerID.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
enum NavigationUI
{
	MAIN = 0,
	LEVEL_SELECTION = 1,
	LEVEL_WHITEBOX = 2,
	PAUSE_MENU = 3,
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
	void SetUI(GameHandlerID gameHandlerID);

	int GetCurrentUINumber() const;

	void Update(float deltaSeconds);
	
	void Render() const;
	void Render_MainMenu() const;
	void Render_LevelSelection() const;

	std::vector<Vertex> m_mainMenuVerts;
	std::vector<Vertex> m_levelSelectionVerts;
	NavigationUI m_navigationUI;
	Camera* m_screenCamera;
};