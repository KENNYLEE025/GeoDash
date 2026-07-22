#include "Game/UIHandler.hpp"

#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Game/Player.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Camera.hpp"

//-----------------------------------------------------------------------------------------------
UIHandler::UIHandler(Game* owner, Camera* screenCamera, BitmapFont* font)
	: m_owner(owner)
	, m_bitmapFont(font)
{
 	m_screenCamera = screenCamera;
	CreateAllUIElements();
}

//-----------------------------------------------------------------------------------------------
UIHandler::~UIHandler()
{
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateAllUIElements()
{
	m_uiElements.resize((int)UIGameHandlerID::COUNT);
	CreateEachUIElementForID(UIGameHandlerID::MAIN_MENU);
	CreateEachUIElementForID(UIGameHandlerID::MAIN_SETTINGS);
	CreateEachUIElementForID(UIGameHandlerID::HOW_TO_PLAY);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_SELECT);
	CreateEachUIElementForID(UIGameHandlerID::PLAYING_LEVEL);
	CreateEachUIElementForID(UIGameHandlerID::PAUSED_MENU);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_CRASH);
	CreateEachUIElementForID(UIGameHandlerID::LEVEL_COMPLETE);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::CreateEachUIElementForID(UIGameHandlerID uiID)
{
	std::vector<Vertex>& plainTextVerts = GetUIElementID(uiID).m_uiPlainTextVerts;
	plainTextVerts.clear();
	AABB2 cameraBox = AABB2(Vec2::ZERO, Vec2(m_screenCamera->GetOrthoTopRight()));

	std::vector<ActivatableButton*>& activatableButtonVerts = GetUIElementID(uiID).m_uiButtons;
	for (ActivatableButton* activatableButton : activatableButtonVerts)
	{
		delete activatableButton;
		activatableButton = nullptr;
	}

	// -------------------------------------------------------------------------------------------
	// Frequently used variables for construction
	float plainTextFontSize = 16.f;
	Vec2 screenCenter = Vec2(m_screenCamera->GetOrthoTopRight().x * 0.5f, m_screenCamera->GetOrthoTopRight().y * 0.5f);
	// float defaultScreenPadding = 20.f;
	Rgba8 defaultTextColor = Rgba8::WHITE;
	Rgba8 defaultBoxColor = Rgba8::GRAY;

	if (uiID == UIGameHandlerID::MAIN_MENU)
	{
		float creditsFont = 12.f;

		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), creditsFont, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "SMU Guildhall - C35 Summer 2026", Vec2(10.f, 20.f), creditsFont, Rgba8::WHITE);

		// Activatable Buttons
		float playButtonScreenCenterOffset = 80.f;
		AABB2 playBox = AABB2(screenCenter.x - playButtonScreenCenterOffset, screenCenter.y - playButtonScreenCenterOffset, screenCenter.x + playButtonScreenCenterOffset, screenCenter.y + playButtonScreenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(this, m_screenCamera, playBox, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "Play", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		float playButtonScreenXCenter = screenCenter.x;
		float playButtonScreenYCenter = screenCenter.y + 200.f;
		float playButtonXOffset = 600.f;
		float playButtonYOffset = 60.f;

		float settingsButtonPositionX = screenCenter.x * 0.66f;
		float settingsButtonPositionY = screenCenter.y;
		float minorIconHalfSize = 45.f;

		float howToPlayButtonPositionX = screenCenter.x * 1.33f;
		float howToPlayButtonPositionY = screenCenter.y;

		AABB2 titleBox = AABB2(playButtonScreenXCenter - playButtonXOffset, playButtonScreenYCenter - playButtonYOffset, playButtonScreenXCenter + playButtonXOffset, playButtonScreenYCenter + playButtonYOffset);
		ActivatableButton* titleButton = new ActivatableButton(this, m_screenCamera, titleBox, UIAction::NOTHING, m_bitmapFont, "Title", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(titleButton);

		AABB2 settingsBox = AABB2(settingsButtonPositionX - minorIconHalfSize, settingsButtonPositionY - minorIconHalfSize, settingsButtonPositionX + minorIconHalfSize, settingsButtonPositionY + minorIconHalfSize);
		ActivatableButton* settingsButton = new ActivatableButton(this, m_screenCamera, settingsBox, UIAction::GOTO_MAIN_SETTINGS, m_bitmapFont, "MainMenuSettings", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(settingsButton);

		AABB2 howToPlayBox = AABB2(howToPlayButtonPositionX - minorIconHalfSize, howToPlayButtonPositionY - minorIconHalfSize, howToPlayButtonPositionX + minorIconHalfSize, howToPlayButtonPositionY + minorIconHalfSize);
		ActivatableButton* howToPlayButton = new ActivatableButton(this, m_screenCamera, howToPlayBox, UIAction::GOTO_HOW_TO_PLAY, m_bitmapFont, "HowToPlay", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(howToPlayButton);
	}
	else if (uiID == UIGameHandlerID::MAIN_SETTINGS)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Audio Settings", Vec2(500.f, 600.f), 50.f);

		float maxSliderX = screenCenter.x * 1.33f;
		float minSliderX = screenCenter.x * 0.75f;

		AABB2 musicVolumeSliderBox = AABB2(minSliderX, screenCenter.y * 0.6f, maxSliderX, screenCenter.y * 0.5f);
		ActivatableButton* musicVolumeSlider = new ActivatableButton(this, m_screenCamera, musicVolumeSliderBox, UIAction::NOTHING, m_bitmapFont, "SliderBar", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(musicVolumeSlider);

		AABB2 soundEffectVolumeSliderBox = AABB2(minSliderX, screenCenter.y * 0.3f, maxSliderX, screenCenter.y * 0.2f);
		ActivatableButton* soundEffectVolumeSlider = new ActivatableButton(this, m_screenCamera, soundEffectVolumeSliderBox, UIAction::NOTHING, m_bitmapFont, "SliderBar", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(soundEffectVolumeSlider);

		float musicVolumeX = RangeMapClamped(m_owner->m_audioHandler->m_musicVolume, 0.f, 1.f, minSliderX, maxSliderX);
		float sfxVolumeX = RangeMapClamped(m_owner->m_audioHandler->m_musicVolume, 0.f, 1.f, minSliderX, maxSliderX);

		m_minMusicVolumeButton = Vec2(musicVolumeX - SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.55f - SLIDER_BUTTON_HALF_SIZE);
		m_maxMusicVolumeButton = Vec2(musicVolumeX + SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.55f + SLIDER_BUTTON_HALF_SIZE);
		AABB2 musicVolumeBox = AABB2(m_minMusicVolumeButton, m_maxMusicVolumeButton);
		ActivatableButton* musicButton = new ActivatableButton(this, m_screenCamera, musicVolumeBox, UIAction::NOTHING, m_bitmapFont, "SliderButton_Music", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(musicButton);
		
		m_minSFXVolumeButton = Vec2(sfxVolumeX - SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.25f - SLIDER_BUTTON_HALF_SIZE);
		m_maxSFXVolumeButton = Vec2(sfxVolumeX + SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.25f + SLIDER_BUTTON_HALF_SIZE);
		AABB2 soundEffectVolumeBox = AABB2(m_minSFXVolumeButton, m_maxSFXVolumeButton);
		ActivatableButton* soundEffectButton = new ActivatableButton(this, m_screenCamera, soundEffectVolumeBox, UIAction::NOTHING, m_bitmapFont, "SliderButton_SFX", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(soundEffectButton);

		float settingsFontSize = 30.f;
		Vec2 soundEffectTextPosition = Vec2(screenCenter.x * 0.98f, screenCenter.y * 0.35f);
		Vec2 musicTextPosition = Vec2(screenCenter.x * 0.95f, screenCenter.y * 0.65f);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "SFX", soundEffectTextPosition, settingsFontSize);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Music", musicTextPosition, settingsFontSize);

		float boxHalfDimensions = 30.f;
		Vec2 backBoxPosition = Vec2(70.f, m_screenCamera->GetOrthoTopRight().y - 70.f);
		AABB2 backBox = AABB2(backBoxPosition.x - boxHalfDimensions, backBoxPosition.y - boxHalfDimensions, backBoxPosition.x + boxHalfDimensions, backBoxPosition.y + boxHalfDimensions);
		ActivatableButton* backButton = new ActivatableButton(this, m_screenCamera, backBox, UIAction::GOTO_MAIN_MENU, m_bitmapFont, "Back", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(backButton);
	}
	else if (uiID == UIGameHandlerID::HOW_TO_PLAY)
	{
		Vec2 backBoxPosition = Vec2(70.f, m_screenCamera->GetOrthoTopRight().y - 70.f);		
		float boxHalfDimensions = 30.f;
		AABB2 backBox = AABB2(backBoxPosition.x - boxHalfDimensions, backBoxPosition.y - boxHalfDimensions, backBoxPosition.x + boxHalfDimensions, backBoxPosition.y + boxHalfDimensions);
		ActivatableButton* backButton = new ActivatableButton(this, m_screenCamera, backBox, UIAction::GOTO_MAIN_MENU, m_bitmapFont, "Back", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(backButton);

		float fontSize = 20.f;
		float spacing = 30.f;
		Vec2 textMinsPosition = Vec2(30.f, backBox.m_mins.y - spacing);
		
		std::string tutorialText = "Use the Left Mouse Button, spacebar, or up arrow to Jump.\n";
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Hold the jump button to keep jumping.\n";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Jump rings can be activated by pressing the jump button.\n";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Jump pads can be activated by the cube touches the pad.\n";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);
		
		tutorialText = "Each color of the pads and rings have its unique effects.\n";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);
		
		// New line
		textMinsPosition.y -= spacing;
		float subheaderYPosition = textMinsPosition.y;

		tutorialText = "-=- Pads -=-";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Yellow : Big Jump Boost";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Blue   : Reverse Gravity";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Purple : Small Jump Boost";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		textMinsPosition = Vec2(830.f, subheaderYPosition);
		
		tutorialText = "-=- Orbs -=-";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Yellow : Regular Jump Boost";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Blue   : Reverse Gravity";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Purple : Small Jump Boost";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		textMinsPosition = Vec2(550.f, textMinsPosition.y - spacing);
		
		tutorialText = "-=- Speed Portal (unscaled) -=-";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Orange speed portal : 0.5x";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Blue speed portal   : 1x";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Green speed portal  : 2x";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Pink speed portal   : 3x";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);

		tutorialText = "Red speed portal    : 4x";
		textMinsPosition.y -= spacing;
		m_bitmapFont->AddVertsForText2D(plainTextVerts, tutorialText, textMinsPosition, fontSize);
	}
	else if (uiID == UIGameHandlerID::LEVEL_SELECT)
	{
		float playButtonScreenCenterOffset = 80.f;
		float centerOffsetY = screenCenter.y - 200.f;
		AABB2 playBox = AABB2(screenCenter.x - playButtonScreenCenterOffset, centerOffsetY - playButtonScreenCenterOffset, screenCenter.x + playButtonScreenCenterOffset, centerOffsetY + playButtonScreenCenterOffset);
		ActivatableButton* buttonToWhiteboxLevel = new ActivatableButton(this, m_screenCamera, playBox, UIAction::PLAY_LEVEL, m_bitmapFont, "PlayLevel", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToWhiteboxLevel);
		
		// ------------------------------------------------------------------------------------------------------------------------
		// The following UI:Action::NOTHING's for these cases arejust saying we are not going to MAJORLY change the game state. 
		// It will ONLY switch the level selection that the user provides using LevelSelection enum class from UIGameHandlerID
		float boxHalfDimensions = 30.f;
		Vec2 leftBoxCenterPosition = Vec2(70.f, screenCenter.y);
		AABB2 leftBox = AABB2(leftBoxCenterPosition.x - boxHalfDimensions, screenCenter.y - boxHalfDimensions, leftBoxCenterPosition.x + boxHalfDimensions, screenCenter.y + boxHalfDimensions);
		ActivatableButton* navLeftButton = new ActivatableButton(this, m_screenCamera, leftBox, UIAction::NOTHING, m_bitmapFont, "NavigateLeft", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(navLeftButton);
	
		Vec2 rightBoxCenterPosition = Vec2(m_screenCamera->GetOrthoTopRight().x - 70.f, screenCenter.y);
		AABB2 rightBox = AABB2(rightBoxCenterPosition.x - boxHalfDimensions, screenCenter.y - boxHalfDimensions, rightBoxCenterPosition.x + boxHalfDimensions, screenCenter.y + boxHalfDimensions);
		ActivatableButton* navRightButton = new ActivatableButton(this, m_screenCamera, rightBox, UIAction::NOTHING, m_bitmapFont, "NavigateRight", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(navRightButton);

		Vec2 backBoxPosition = Vec2(70.f, m_screenCamera->GetOrthoTopRight().y - 70.f);
		AABB2 backBox = AABB2(backBoxPosition.x - boxHalfDimensions, backBoxPosition.y - boxHalfDimensions, backBoxPosition.x + boxHalfDimensions, backBoxPosition.y + boxHalfDimensions);
		ActivatableButton* backButton = new ActivatableButton(this, m_screenCamera, backBox, UIAction::GOTO_MAIN_MENU, m_bitmapFont, "Back", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(backButton);
	}
	else if (uiID == UIGameHandlerID::PAUSED_MENU)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Game Paused", Vec2(screenCenter.x * 0.65f, screenCenter.y * 1.33f), 50.f);

		float screenCenterOffset = 40.f;
		AABB2 backBoxLocation = AABB2(screenCenter.x * 0.75f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 0.75f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(this, m_screenCamera, backBoxLocation, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "LevelSelect", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		AABB2 retryBoxLocation = AABB2(screenCenter.x * 1.25f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 1.25f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToRetry = new ActivatableButton(this, m_screenCamera, retryBoxLocation, UIAction::RESTART_LEVEL, m_bitmapFont, "Retry", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToRetry);

		float maxSliderX = screenCenter.x * 1.33f;
		float minSliderX = screenCenter.x * 0.75f;

		AABB2 musicVolumeSliderBox = AABB2(minSliderX, screenCenter.y * 0.6f, maxSliderX, screenCenter.y * 0.5f);
		ActivatableButton* musicVolumeSlider = new ActivatableButton(this, m_screenCamera, musicVolumeSliderBox, UIAction::NOTHING, m_bitmapFont, "SliderBar", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(musicVolumeSlider);

		AABB2 soundEffectVolumeSliderBox = AABB2(minSliderX, screenCenter.y * 0.3f, maxSliderX, screenCenter.y * 0.2f);
		ActivatableButton* soundEffectVolumeSlider = new ActivatableButton(this, m_screenCamera, soundEffectVolumeSliderBox, UIAction::NOTHING, m_bitmapFont, "SliderBar", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(soundEffectVolumeSlider);

		float musicVolumeX = RangeMapClamped(m_owner->m_audioHandler->m_musicVolume, 0.f, 1.f, minSliderX, maxSliderX);
		float sfxVolumeX = RangeMapClamped(m_owner->m_audioHandler->m_musicVolume, 0.f, 1.f, minSliderX, maxSliderX);

		m_minMusicVolumeButton = Vec2(musicVolumeX - SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.55f - SLIDER_BUTTON_HALF_SIZE);
		m_maxMusicVolumeButton = Vec2(musicVolumeX + SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.55f + SLIDER_BUTTON_HALF_SIZE);
		AABB2 musicVolumeBox = AABB2(m_minMusicVolumeButton, m_maxMusicVolumeButton);
		ActivatableButton* musicButton = new ActivatableButton(this, m_screenCamera, musicVolumeBox, UIAction::NOTHING, m_bitmapFont, "SliderButton_Music", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(musicButton);

		m_minSFXVolumeButton = Vec2(sfxVolumeX - SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.25f - SLIDER_BUTTON_HALF_SIZE);
		m_maxSFXVolumeButton = Vec2(sfxVolumeX + SLIDER_BUTTON_HALF_SIZE, screenCenter.y * 0.25f + SLIDER_BUTTON_HALF_SIZE);
		AABB2 soundEffectVolumeBox = AABB2(m_minSFXVolumeButton, m_maxSFXVolumeButton);
		ActivatableButton* soundEffectButton = new ActivatableButton(this, m_screenCamera, soundEffectVolumeBox, UIAction::NOTHING, m_bitmapFont, "SliderButton_SFX", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(soundEffectButton);

		float settingsFontSize = 30.f;
		Vec2 soundEffectTextPosition = Vec2(screenCenter.x * 0.98f, screenCenter.y * 0.35f);
		Vec2 musicTextPosition = Vec2(screenCenter.x * 0.95f, screenCenter.y * 0.65f);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "SFX", soundEffectTextPosition, settingsFontSize);
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "Music", musicTextPosition, settingsFontSize);
	}
	else if (uiID == UIGameHandlerID::LEVEL_CRASH)
	{
		m_bitmapFont->AddVertsForText2D(plainTextVerts, "You have crashed!: Press SPACE to retry or ESC to go back", Vec2(350.f, 450.f), plainTextFontSize, Rgba8::WHITE);

		float screenCenterOffset = 40.f;
		AABB2 backBoxLocation = AABB2(screenCenter.x * 0.75f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 0.75f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(this, m_screenCamera, backBoxLocation, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "LevelSelect", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		AABB2 retryBoxLocation = AABB2(screenCenter.x * 1.25f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 1.25f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToRetry = new ActivatableButton(this, m_screenCamera, retryBoxLocation, UIAction::RESTART_LEVEL, m_bitmapFont, "Retry", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToRetry);
	}
	else if (uiID == UIGameHandlerID::LEVEL_COMPLETE)
	{
		AABB2 levelCompleteBox = AABB2(300.f, cameraBox.m_maxs.y * 0.5f + 150.f, 1300.f, cameraBox.m_maxs.y * 0.5f + 250.f);
		ActivatableButton* levelCompleteButton = new ActivatableButton(this, m_screenCamera, levelCompleteBox, UIAction::NOTHING, m_bitmapFont, "LevelComplete", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(levelCompleteButton);

		float screenCenterOffset = 40.f;
		AABB2 backBoxLocation = AABB2(screenCenter.x * 0.75f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 0.75f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToLevelSelect = new ActivatableButton(this, m_screenCamera, backBoxLocation, UIAction::GOTO_LEVEL_SELECT, m_bitmapFont, "LevelSelect", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToLevelSelect);

		AABB2 retryBoxLocation = AABB2(screenCenter.x * 1.25f - screenCenterOffset, screenCenter.y * 0.75f - screenCenterOffset, screenCenter.x * 1.25f + screenCenterOffset, screenCenter.y * 0.75f + screenCenterOffset);
		ActivatableButton* buttonToRetry = new ActivatableButton(this, m_screenCamera, retryBoxLocation, UIAction::RESTART_LEVEL, m_bitmapFont, "Retry", defaultBoxColor, defaultTextColor);
		activatableButtonVerts.push_back(buttonToRetry);
	}
}

//-----------------------------------------------------------------------------------------------
void UIHandler::StartupCameraUI()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//------------------------------------------------------------------------------------------------
void UIHandler::SetUI(UIGameHandlerID gameHandlerID)
{
	switch (gameHandlerID)
	{
		case		UIGameHandlerID::MAIN_MENU:					m_navigationUI = UIGameHandlerID::MAIN_MENU;			break;
		case		UIGameHandlerID::MAIN_SETTINGS:				m_navigationUI = UIGameHandlerID::MAIN_SETTINGS;		break;
		case		UIGameHandlerID::LEVEL_SELECT:				m_navigationUI = UIGameHandlerID::LEVEL_SELECT;			break;
		case		UIGameHandlerID::HOW_TO_PLAY:				m_navigationUI = UIGameHandlerID::HOW_TO_PLAY;			break;
		case		UIGameHandlerID::PLAYING_LEVEL:				m_navigationUI = UIGameHandlerID::PLAYING_LEVEL;		break;
		case		UIGameHandlerID::PAUSED_MENU:				m_navigationUI = UIGameHandlerID::PAUSED_MENU;			break;
		case		UIGameHandlerID::LEVEL_CRASH:				m_navigationUI = UIGameHandlerID::LEVEL_CRASH;			break;
		case		UIGameHandlerID::LEVEL_COMPLETE:			m_navigationUI = UIGameHandlerID::LEVEL_COMPLETE;		break;
		default:	ERROR_AND_DIE(Stringf("Invalid UI Number : %i", gameHandlerID));
	}
}

//-----------------------------------------------------------------------------------------------
UIAction UIHandler::Update(UIGameHandlerID& gameState, float deltaSeconds)
{
	UNUSED(deltaSeconds);
	for (ActivatableButton* button : m_uiElements.at((size_t)gameState).m_uiButtons)
	{
		UIAction action = button->Update();
		bool isNavigatingLevelSelection = m_owner->m_gameState == UIGameHandlerID::LEVEL_SELECT && action == UIAction::NOTHING;
		if (isNavigatingLevelSelection)
		{
			Update_LevelSelectionUI(button);
		}

		bool isReplayingAfterCompletion = m_owner->m_gameState == UIGameHandlerID::LEVEL_COMPLETE && action == UIAction::RESTART_LEVEL;
		if (isReplayingAfterCompletion)
		{
			m_owner->ResetGameplayStatsOnLevel();
		}

		if (action != UIAction::NOTHING)	return action;
	}

	return UIAction::NOTHING;
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Update_LevelSelectionUI(ActivatableButton* button)
{
	if (!button->m_isClicked) return;
	int levelSelectionIndex = (int)m_owner->m_levelSelection;
	int firstLevelSelection = (int)LevelSelection::FIRST_LEVEL;
	int lastLevelSelection = (int)LevelSelection::LAST_LEVEL;
	
	std::string buttonName = button->m_buttonTextureName;
	if (buttonName == "NavigateLeft")
	{
		levelSelectionIndex--;
		button->m_isClicked = false;
		if (levelSelectionIndex < 0)
		{
			levelSelectionIndex = lastLevelSelection;
		}
	}
	else if (buttonName == "NavigateRight")
	{
		levelSelectionIndex++;
		button->m_isClicked = false;
		if (levelSelectionIndex > lastLevelSelection)
		{
			levelSelectionIndex = firstLevelSelection;
		}
	}
	m_owner->m_levelSelection = (LevelSelection)levelSelectionIndex;
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render(UIGameHandlerID currentState) const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);

	std::vector<Vertex> textVerts = m_uiElements.at((size_t)currentState).m_uiPlainTextVerts;
	std::vector<ActivatableButton*> buttonVerts = m_uiElements.at((size_t)currentState).m_uiButtons;

	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());

	for (ActivatableButton* button : buttonVerts)
	{
		button->Render();
	}

	if (currentState == UIGameHandlerID::LEVEL_SELECT)
	{
		LevelSelection levelSelectionIndex = m_owner->m_levelSelection;
		std::string levelSelectonName = "-=- Level -=-\n";
		switch (levelSelectionIndex)
		{
			case LevelSelection::TUTORIAL:
				levelSelectonName += "Tutorial";
				break;
			case LevelSelection::FIRE_AURA:
				levelSelectonName += "Fire Aura";
				break;
			case LevelSelection::BASE_AFTER_BASE:
				levelSelectonName += "Base After Base";
				break;
			case LevelSelection::CANT_LET_GO:
				levelSelectonName += "Can't Let Go";
				break;
			case LevelSelection::TEST_LEVEL:
				levelSelectonName += "Test Level - Do not play!";
				break;
			default:
				break;
		}

		std::vector<Vertex> verts;
		float xBoxOffset = 400.f;
		float yBoxOffset = 50.f;
		Vec2 boxLocation = Vec2(m_screenCamera->GetOrthoTopRight().x * 0.5f, m_screenCamera->GetOrthoTopRight().y * 0.5f + 150.f);
		AABB2 levelNameBox = AABB2(boxLocation.x - xBoxOffset, boxLocation.y - yBoxOffset, boxLocation.x + xBoxOffset, boxLocation.y + yBoxOffset);
		m_bitmapFont->AddVertsForTextInBox2D(verts, levelSelectonName, levelNameBox, 50.f);
		
		g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}
		
	if (currentState == UIGameHandlerID::PLAYING_LEVEL)
	{
		if (m_owner->m_canRenderDebugInfo)
		{
			// Render_GDCoordsUI();
			Render_GameplayStats();
			std::vector<Vertex> verts;
			// Vec2 basisNormal = g_app->m_game->m_player->m_orientedHitbox.m_iBasisNormal;
			// m_bitmapFont->AddVertsForText2D(verts, Stringf("Orientation Basis: %.2f, %.2f", basisNormal.x, basisNormal.y), Vec2(10.f, 200.f), 15.f, Rgba8::WHITE);
			// m_bitmapFont->AddVertsForText2D(verts, Stringf("Orientation Basis Degrees : %.1f", Atan2Degrees(basisNormal.y, basisNormal.x)), Vec2(10.f, 220.f), 15.f, Rgba8::WHITE);

			g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
			g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
			g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
		}

		Render_PlayerProgression();
	}

	if (currentState == UIGameHandlerID::LEVEL_CRASH)
	{
		Player*& player = m_owner->m_player;
		if (!player) return;
		
		std::vector<Vertex> verts;
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Progress Percentage: %.2f", player->m_playerProgressPercentage), Vec2(650.f, 420.f), 16.f, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Attempts: %i", m_owner->m_gameplayStatsOnLevel.m_attemptCount), Vec2(650.f, 400.f), 16.f, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Jumps: %i", m_owner->m_gameplayStatsOnLevel.m_jumpCount), Vec2(650.f, 380.f), 16.f, Rgba8::WHITE);
		
		int seconds = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer % 60;
		int minutes = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer / 60;
		int hours = minutes / 60;
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Playtime: %ih %im %is", hours, minutes, seconds), Vec2(650.f, 360.f), 16.f);

		g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}

	if (currentState == UIGameHandlerID::LEVEL_COMPLETE)
	{
		Player*& player = m_owner->m_player;
		if (!player) return;

		std::vector<Vertex> verts;
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Progress Percentage: %.2f", player->m_playerProgressPercentage), Vec2(650.f, 420.f), 16.f, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Attempts: %i", m_owner->m_gameplayStatsOnLevel.m_attemptCount), Vec2(650.f, 400.f), 16.f, Rgba8::WHITE);
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Jumps: %i", m_owner->m_gameplayStatsOnLevel.m_jumpCount), Vec2(650.f, 380.f), 16.f, Rgba8::WHITE);

		int seconds = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer % 60;
		int minutes = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer / 60;
		int hours = minutes / 60;
		m_bitmapFont->AddVertsForText2D(verts, Stringf("Playtime: %ih %im %is", hours, minutes, seconds), Vec2(650.f, 360.f), 16.f);

		g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_GDCoordsUI() const
{
	float screenPadding = 10.f;
	float fontSize = 16.f;

	Player*& player = m_owner->m_player;
	if (!player)	return;

	std::vector<Vertex> verts; 
	Vec2 cubeCurrentGDCoords = Vec2(player->m_cubeCurrentPosition.x, player->m_cubeCurrentPosition.y);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("FPS: %.2f", 1.f / g_app->m_game->m_gameClock.GetDeltaSeconds()), Vec2(screenPadding, 190.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cube position: (%.0f, %.0f)]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 130.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[On Ground: %s]", player->m_isGrounded ? "TRUE" : "FALSE"), Vec2(screenPadding, 100.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Flip Gravity: %s]", player->m_isGravityReversed ? "TRUE" : "FALSE"), Vec2(screenPadding, 70.f), fontSize);
	// m_bitmapFont->AddVertsForText2D(verts, Stringf("[Can Activate Orb On Click]", cubeCurrentGDCoords.x, cubeCurrentGDCoords.y), Vec2(screenPadding, 40), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Collided with Object Once: %s]", player->m_isAlive ? "No" : "Yes"), Vec2(screenPadding, screenPadding), fontSize);
	
	AABB2 screenBox = AABB2(Vec2::ZERO, m_screenCamera->GetOrthoTopRight());
	Vec2 mouseCursorPos = g_engine->m_window->GetNormalizedMouseUV();
	m_bitmapFont->AddVertsForText2D(verts, Stringf("[Cursor Player GD Coords: %.0f, %.0f", screenBox.GetPointAtUV(mouseCursorPos).x + player->m_cubeCurrentPosition.x, screenBox.GetPointAtUV(mouseCursorPos).y), Vec2(screenPadding, 750.f), fontSize);

	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_GameplayStats() const
{
	float fontSize = 16.f;

	Player*& player = m_owner->m_player;
	if (!player)	return;
	
	std::vector<Vertex> verts;
	m_bitmapFont->AddVertsForText2D(verts, Stringf("Attempt: %i", m_owner->m_gameplayStatsOnLevel.m_attemptCount), Vec2(20.f, 60.f), fontSize);
	m_bitmapFont->AddVertsForText2D(verts, Stringf("Jump Count: %i", m_owner->m_gameplayStatsOnLevel.m_jumpCount), Vec2(20.f, 40.f), fontSize);

	int seconds = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer % 60;
	int minutes = (int)m_owner->m_gameplayStatsOnLevel.m_levelTimer / 60;
	int hours = minutes / 60;

	m_bitmapFont->AddVertsForText2D(verts, Stringf("Playtime: %ih %im %is", hours, minutes, seconds), Vec2(20.f, 20.f), fontSize);
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
void UIHandler::Render_PlayerProgression() const
{
	Player*& player = m_owner->m_player;
	if (!player)	return;
	
	std::vector<Vertex> verts;
	float fontSize = 10.f;
	m_bitmapFont->AddVertsForText2D(verts, Stringf("Progress: %.2f", player->m_playerProgressPercentage), Vec2(740.f, 790.f), fontSize);
	
	g_engine->m_renderer->BindTexture(&m_bitmapFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
UIScreen& UIHandler::GetUIElementID(UIGameHandlerID screenID)
{
	return m_uiElements[(int)screenID];
}

//-----------------------------------------------------------------------------------------------
UIScreen const& UIHandler::GetUIElementID(UIGameHandlerID screenID) const
{
	return m_uiElements[(int)screenID];
}