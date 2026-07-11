#pragma once

// ------------------------------------------------------------------------------------------------------
// Base Constants
constexpr float TILE_TO_GD_UNITS = 30.f;

// ------------------------------------------------------------------------------------------------------
// Camera Mins and Maxs Constants
constexpr float MIN_CAMERA_Y_POSITION_FACTOR = 0.33f;
constexpr float MAX_CAMERA_Y_POSITION_FACTOR = 0.75f;

// ------------------------------------------------------------------------------------------------------
// Player Horizontal Speeds
constexpr float SPEED_0_5X = 8.37193492997f * TILE_TO_GD_UNITS;
constexpr float SPEED_1X   = 10.385920016f * TILE_TO_GD_UNITS;
constexpr float SPEED_2X   = 12.9139068572f * TILE_TO_GD_UNITS;
constexpr float SPEED_3X   = 15.5998939207f * TILE_TO_GD_UNITS;
constexpr float SPEED_4X   = 19.199864833f * TILE_TO_GD_UNITS;

// ------------------------------------------------------------------------------------------------------
// Cube Physics
constexpr float PLAYER_DEFAULT_JUMP_FORCE	= 21.291136f * TILE_TO_GD_UNITS;
constexpr float PLAYER_GRAVITY_ACCELERATION = 97.08060f * TILE_TO_GD_UNITS;
constexpr float MAX_PLAYER_Y_SPEED			= -28.f * TILE_TO_GD_UNITS; // Tune separately; do not multiply by gravity.
constexpr float CUBE_ANGULAR_VELOCITY		= 360.f;

// ------------------------------------------------------------------------------------------------------
// Player Interactables
constexpr float PINK_RING_JUMP_FORCE	= PLAYER_DEFAULT_JUMP_FORCE * (1.37f / 1.95f);
constexpr float PINK_PAD_JUMP_FORCE		= PLAYER_DEFAULT_JUMP_FORCE * (1.79f / 1.95f);
constexpr float YELLOW_RING_JUMP_FORCE	= PLAYER_DEFAULT_JUMP_FORCE * (1.91f / 1.95f);
constexpr float YELLOW_PAD_JUMP_FORCE	= PLAYER_DEFAULT_JUMP_FORCE * (2.77f / 1.95f);
constexpr float BLUE_RING_JUMP_FORCE	= PLAYER_DEFAULT_JUMP_FORCE * (1.37f / 1.95f);
constexpr float BLUE_PAD_JUMP_FORCE		= PLAYER_DEFAULT_JUMP_FORCE * (1.37f / 1.95f);