#pragma once

//-----------------------------------------------------------------------------------------------
enum class UIGameHandlerID
{
	MAIN_MENU = 0,
	LEVEL_SELECT,
	LEVEL_WHITEBOX,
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
	FIRE_AURA,
	BASE_AFTER_BASE,
	CANT_LET_GO,
	FIRST_LEVEL = FIRE_AURA,
	LAST_LEVEL = CANT_LET_GO
};