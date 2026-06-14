#pragma once

#include "Game/ActivatableButton.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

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
	UIHandler(Camera* screenCamera, BitmapFont* font);
	~UIHandler();

	void CreateAllUIElements();
	void CreateEachUIElementForID(UIGameHandlerID uiID);

	void StartupCameraUI();

	void SetUI(UIGameHandlerID gameHandlerID);

	UIGameHandlerID GetCurrentUINumber() const;

	void Update(UIGameHandlerID& gameState, float deltaSeconds);
	
	void Render() const;

	void RenderGDCoordsUI() const;

	UIScreen& GetUIElementID(UIGameHandlerID screenID);
	UIScreen const& GetUIElementID(UIGameHandlerID screenID) const;

public:
	std::vector<UIScreen> m_uiElements;
	UIGameHandlerID m_navigationUI;
	Camera* m_screenCamera;

	BitmapFont* m_bitmapFont = nullptr;
};