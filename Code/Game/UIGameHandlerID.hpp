#pragma once

//-----------------------------------------------------------------------------------------------
enum class UIGameHandlerID
{
	MAIN_MENU = 0,
	MAIN_SETTINGS,
	LEVEL_SELECT,
	PLAYING_LEVEL,
	PAUSED_MENU,
	LEVEL_CRASH,
	LEVEL_COMPLETE,
	COUNT
};

//-----------------------------------------------------------------------------------------------
enum class UIAction
{
	NONE = -1,
	GOTO_MAIN_MENU = 0,
	GOTO_LEVEL_SELECT,
	GOTO_MAIN_SETTINGS,
	PLAY_LEVEL,
	PAUSE_GAME,
	RESUME_GAME,
	CRASH_PLAYER,
	RESTART_LEVEL,
	COMPLETE_LEVEL,
	NOTHING,
	COUNT
};

//-----------------------------------------------------------------------------------------------
enum class LevelSelection
{
	NONE = -1,
	TUTORIAL,
	FIRE_AURA,
	BASE_AFTER_BASE,
	CANT_LET_GO,
	TEST_LEVEL,
	FIRST_LEVEL = TUTORIAL,
	LAST_LEVEL = TEST_LEVEL
};