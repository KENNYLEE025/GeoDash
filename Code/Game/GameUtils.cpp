#include "Game/GameUtils.hpp"

//-----------------------------------------------------------------------------------------------
AABB2 GetPlayerRegularBoundsFromPosition(Vec2 const& position)
{
	float const HALF_DIMENSIONS = 15.f;
	AABB2 cubeBox = AABB2(position.x - HALF_DIMENSIONS, position.y - HALF_DIMENSIONS, position.x + HALF_DIMENSIONS, position.y + HALF_DIMENSIONS);
	return cubeBox;
}

//-----------------------------------------------------------------------------------------------
AABB2 GetPlayerPlatformBoundsFromPosition(Vec2 const& position)
{
	float const HALF_DIMENSIONS = 4.f;
	AABB2 cubeBox = AABB2(position.x - HALF_DIMENSIONS, position.y - HALF_DIMENSIONS, position.x + HALF_DIMENSIONS, position.y + HALF_DIMENSIONS);
	return cubeBox;
}

//-----------------------------------------------------------------------------------------------
Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords)
{
	return Vec2(tileCoords.x * 15.f, tileCoords.y * 15.f);
}

//-----------------------------------------------------------------------------------------------
AABB2 GetWorldHitboxCoordsFromSprite(AABB2 spriteHitbox, Vec2 position)
{
	Vec2 adjustedMins = position - spriteHitbox.m_mins;
	Vec2 adjustedMaxs = position + spriteHitbox.m_maxs;
	return AABB2(adjustedMins, adjustedMaxs);
}
