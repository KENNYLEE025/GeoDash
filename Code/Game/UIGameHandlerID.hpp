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
	PLAY_WHITEBOX_LEVEL,
	PAUSE_GAME,
	RESUME_GAME,
	CRASH_PLAYER,
	RESTART_LEVEL,
	COMPLETE_LEVEL,
	NOTHING,
	COUNT
};