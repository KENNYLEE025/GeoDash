#pragma once

// ------------------------------------------------------------------------------------------------------
constexpr float CUBE_JUMP_FORCE_SCALE = 11.0f;
constexpr float CUBE_JUMP_GRAVITY_SCALE = 112.0f;

// ------------------------------------------------------------------------------------------------------
// These values are already multiplied by 30 for GD Unit conversion
constexpr float CUBE_DEFAULT_SPEED					= 311.58f;								// 10.386 tile units
constexpr float PLAYER_DEFAULT_JUMP_FORCE			= 58.5f * CUBE_JUMP_FORCE_SCALE;		// 1.95 tile units 
constexpr float PLAYER_GRAVITY_ACCELERATION			= 26.28f * CUBE_JUMP_GRAVITY_SCALE;		// -0.876 tile units
constexpr float MAX_PLAYER_Y_SPEED					= -78.f * CUBE_JUMP_GRAVITY_SCALE;		// 2.6 tile units
constexpr float CUBE_ANGULAR_VELOCITY				= 360.f;

constexpr float MIN_CAMERA_Y_POSITION_FACTOR		= 0.33f;
constexpr float MAX_CAMERA_Y_POSITION_FACTOR		= 0.75f;

constexpr float YELLOW_RING_JUMP_FORCE				= 57.3f * CUBE_JUMP_FORCE_SCALE;
constexpr float YELLOW_PAD_JUMP_FORCE				= 2.77f * 30.f * CUBE_JUMP_FORCE_SCALE;
constexpr float BLUE_RING_JUMP_FORCE				= 1.37f * 30.f * CUBE_JUMP_FORCE_SCALE;
constexpr float BLUE_PAD_JUMP_FORCE					= 1.37f * 30.f * CUBE_JUMP_FORCE_SCALE;