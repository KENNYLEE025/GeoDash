#include "Game/GameUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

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


//-----------------------------------------------------------------------------------------------
float GetNormalizedRotation90(float rotationDegrees)
{
	float normalizedRotation = rotationDegrees;

	while (normalizedRotation < 0.f)
	{
		normalizedRotation += 360.f;
	}
	while (normalizedRotation >= 360.f)
	{
		normalizedRotation -= 360.f;
	}

	if (AbsValue(normalizedRotation - 0.f) < 45.f)		return 0.f;
	if (AbsValue(normalizedRotation - 90.f) < 45.f)		return 90.f;
	if (AbsValue(normalizedRotation - 180.f) < 45.f)	return 180.f;
	if (AbsValue(normalizedRotation - 270.f) < 45.f)	return 270.f;

	return 0.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 RotateLocalPointAroundCenter90(Vec2 const& localPoint, float rotationDegrees)
{
	float rotation = GetNormalizedRotation90(rotationDegrees);

	Vec2 localCenter = Vec2(0.5f, 0.5f);
	Vec2 offset = localPoint - localCenter;

	if (AbsValue(rotation - 0.f) <= EPSILON)
	{
		return localCenter + offset;
	}

	if (AbsValue(rotation - 90.f) <= EPSILON)
	{
		return localCenter + Vec2(offset.y, -offset.x);
	}

	if (AbsValue(rotation - 180.f) <= EPSILON)
	{
		return localCenter + Vec2(-offset.x, -offset.y);
	}

	if (AbsValue(rotation - 270.f) <= EPSILON)
	{
		return localCenter + Vec2(-offset.y, offset.x);
	}

	return localPoint;
}

//-----------------------------------------------------------------------------------------------
Vec2 FlipLocalPointAroundCenter(Vec2 const& localPoint, bool flipX, bool flipY)
{
	Vec2 flippedPoint = localPoint;

	if (flipX)
	{
		flippedPoint.x = 1.f - flippedPoint.x;
	}

	if (flipY)
	{
		flippedPoint.y = 1.f - flippedPoint.y;
	}

	return flippedPoint;
}

//-----------------------------------------------------------------------------------------------
AABB2 GetTransformedWorldAABBFromLocalBox(Vec2 const& worldCenter, AABB2 const& localBox, float rotationDegrees, bool flipX, bool flipY)
{
	Vec2 localBottomLeft = Vec2(localBox.m_mins.x, localBox.m_mins.y);
	Vec2 localBottomRight = Vec2(localBox.m_maxs.x, localBox.m_mins.y);
	Vec2 localTopRight = Vec2(localBox.m_maxs.x, localBox.m_maxs.y);
	Vec2 localTopLeft = Vec2(localBox.m_mins.x, localBox.m_maxs.y);

	localBottomLeft = FlipLocalPointAroundCenter(localBottomLeft, flipX, flipY);
	localBottomRight = FlipLocalPointAroundCenter(localBottomRight, flipX, flipY);
	localTopRight = FlipLocalPointAroundCenter(localTopRight, flipX, flipY);
	localTopLeft = FlipLocalPointAroundCenter(localTopLeft, flipX, flipY);

	localBottomLeft = RotateLocalPointAroundCenter90(localBottomLeft, rotationDegrees);
	localBottomRight = RotateLocalPointAroundCenter90(localBottomRight, rotationDegrees);
	localTopRight = RotateLocalPointAroundCenter90(localTopRight, rotationDegrees);
	localTopLeft = RotateLocalPointAroundCenter90(localTopLeft, rotationDegrees);

	Vec2 worldBottomLeft = worldCenter + Vec2((localBottomLeft.x - 0.5f) * GD_UNITS_PER_TILE, (localBottomLeft.y - 0.5f) * GD_UNITS_PER_TILE);
	Vec2 worldBottomRight = worldCenter + Vec2((localBottomRight.x - 0.5f) * GD_UNITS_PER_TILE, (localBottomRight.y - 0.5f) * GD_UNITS_PER_TILE);
	Vec2 worldTopRight = worldCenter + Vec2((localTopRight.x - 0.5f) * GD_UNITS_PER_TILE, (localTopRight.y - 0.5f) * GD_UNITS_PER_TILE);
	Vec2 worldTopLeft = worldCenter + Vec2((localTopLeft.x - 0.5f) * GD_UNITS_PER_TILE, (localTopLeft.y - 0.5f) * GD_UNITS_PER_TILE);

	float minsX = GetMin(GetMin(worldBottomLeft.x, worldBottomRight.x), GetMin(worldTopRight.x, worldTopLeft.x));
	float minsY = GetMin(GetMin(worldBottomLeft.y, worldBottomRight.y), GetMin(worldTopRight.y, worldTopLeft.y));
	float maxsX = GetMax(GetMax(worldBottomLeft.x, worldBottomRight.x), GetMax(worldTopRight.x, worldTopLeft.x));
	float maxsY = GetMax(GetMax(worldBottomLeft.y, worldBottomRight.y), GetMax(worldTopRight.y, worldTopLeft.y));

	return AABB2(Vec2(minsX, minsY), Vec2(maxsX, maxsY));
}