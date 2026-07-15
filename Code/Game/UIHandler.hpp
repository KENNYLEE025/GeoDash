#pragma once

#include "Game/ActivatableButton.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

class Game;

//-----------------------------------------------------------------------------------------------
struct UIScreen
{
	std::vector<Vertex> m_uiPlainTextVerts;
	std::vector<ActivatableButton*> m_uiButtons;
};

//-----------------------------------------------------------------------------------------------
class UIHandler
{
public:
	UIHandler() = default;
	UIHandler(Game* owner, Camera* screenCamera, BitmapFont* font);
	~UIHandler();

	void CreateAllUIElements();
	void CreateEachUIElementForID(UIGameHandlerID uiID);
	void StartupCameraUI();
	void SetUI(UIGameHandlerID gameHandlerID);

	UIAction Update(UIGameHandlerID& gameState, float deltaSeconds);
	void	 Update_LevelSelectionUI(ActivatableButton* button);

	void Render(UIGameHandlerID currentState) const;

	void Render_GDCoordsUI() const;
	void Render_GameplayStats() const;
	void Render_PlayerProgression() const;

	UIScreen& GetUIElementID(UIGameHandlerID screenID);
	UIScreen const& GetUIElementID(UIGameHandlerID screenID) const;

public:
	Game* m_owner = nullptr;
	std::vector<UIScreen> m_uiElements;
	UIGameHandlerID m_navigationUI;
	Camera* m_screenCamera;

	BitmapFont* m_bitmapFont = nullptr;
};