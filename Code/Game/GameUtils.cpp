#include "Game/GameUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB2 GetPlayerBoundsFromPosition(Vec2 const& position)
{
	float const HALF_DIMENSIONS = 15.f;
	AABB2 cubeBox = AABB2(position.x - HALF_DIMENSIONS, position.y - HALF_DIMENSIONS, position.x + HALF_DIMENSIONS, position.y + HALF_DIMENSIONS);
	return cubeBox;
}

//-----------------------------------------------------------------------------------------------
Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords)
{
	return Vec2(tileCoords.x * 15.f, tileCoords.y * 15.f);
}