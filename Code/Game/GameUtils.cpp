#include "Game/GameUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB2 GetPlayerBoundsFromPosition(Vec2 const& position)
{
	float const HALF_DIMENSIONS = 15.f;
	AABB2 cubeBox = AABB2(position.x - HALF_DIMENSIONS, position.y - HALF_DIMENSIONS, position.x + HALF_DIMENSIONS, position.y + HALF_DIMENSIONS);
	return cubeBox;
}