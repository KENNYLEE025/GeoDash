#pragma once

#include "Game/ActivatableButton.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
class UIHandler
{
public:
	UIHandler() = default;
	UIHandler(Camera* screenCamera, BitmapFont* font);
	~UIHandler();

	void StartupCameraUI();

	void CreateActivatableButtonsForMainMenu();

	void CreateVertsForMainMenu();
	void CreateVertsForLevelSelection();
	void CreateVertsForWhiteboxLevel();
	void CreateVertsForPausedMenu();
	void CreateVertsForLevelComplete();
	void CreateVertsForLevelCrash();

	void SetUI(UIGameHandlerID gameHandlerID);

	UIGameHandlerID GetCurrentUINumber() const;

	void Update(UIGameHandlerID& gameState, float deltaSeconds);
	
	void Render() const;
	void Render_MainMenu() const;
	void Render_LevelSelection() const;
	void Render_WhiteboxLevel() const;
	void Render_PausedMenu() const;
	void Render_LevelComplete() const;
	void Render_LevelCrash() const;

	void RenderGDCoordsUI() const;

public:
	std::vector<Vertex> m_mainMenuVerts;
	std::vector<Vertex> m_levelSelectionVerts;
	std::vector<Vertex> m_whiteboxLevelVerts;
	std::vector<Vertex> m_pausedMenuVerts;
	std::vector<Vertex> m_levelCompleteVerts;
	std::vector<Vertex> m_levelCrashVerts;
	
	std::vector<ActivatableButton*> m_uiButtons;

	UIGameHandlerID m_navigationUI;
	Camera* m_screenCamera;

	BitmapFont* m_bitmapFont = nullptr;
};