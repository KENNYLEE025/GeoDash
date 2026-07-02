#pragma once

// ------------------------------------------------------------------------------------------------------
// Base Constants
constexpr float TILE_TO_GD_UNITS					= 30.f;

// ------------------------------------------------------------------------------------------------------
// Camera Mins and Maxs Constants
constexpr float MIN_CAMERA_Y_POSITION_FACTOR		= 0.33f;
constexpr float MAX_CAMERA_Y_POSITION_FACTOR		= 0.75f;

// ------------------------------------------------------------------------------------------------------
// Player Constants
constexpr float CUBE_JUMP_FORCE_SCALE				= 11.0f;
constexpr float CUBE_JUMP_GRAVITY_SCALE				= 112.0f;

constexpr float SPEED_0_5X							= 8.372f	* TILE_TO_GD_UNITS;	
constexpr float SPEED_1X							= 10.386f	* TILE_TO_GD_UNITS;	
constexpr float SPEED_2X							= 12.914f	* TILE_TO_GD_UNITS;	
constexpr float SPEED_3X							= 15.6f		* TILE_TO_GD_UNITS;	
constexpr float SPEED_4X							= 19.2f		* TILE_TO_GD_UNITS;	



constexpr float PLAYER_DEFAULT_JUMP_FORCE			= 1.95f		* TILE_TO_GD_UNITS * CUBE_JUMP_FORCE_SCALE;		
constexpr float PLAYER_GRAVITY_ACCELERATION			= 0.876f	* TILE_TO_GD_UNITS * CUBE_JUMP_GRAVITY_SCALE;	
constexpr float MAX_PLAYER_Y_SPEED					= -2.6f		* TILE_TO_GD_UNITS * CUBE_JUMP_GRAVITY_SCALE;	
constexpr float CUBE_ANGULAR_VELOCITY				= 360.f;

// ------------------------------------------------------------------------------------------------------
// Player Interactable Constants
constexpr float YELLOW_RING_JUMP_FORCE				= 1.91f		* TILE_TO_GD_UNITS * CUBE_JUMP_FORCE_SCALE;
constexpr float YELLOW_PAD_JUMP_FORCE				= 2.77f		* TILE_TO_GD_UNITS * CUBE_JUMP_FORCE_SCALE;
constexpr float BLUE_RING_JUMP_FORCE				= 1.37f		* TILE_TO_GD_UNITS * CUBE_JUMP_FORCE_SCALE;
constexpr float BLUE_PAD_JUMP_FORCE					= 1.37f		* TILE_TO_GD_UNITS * CUBE_JUMP_FORCE_SCALE;


