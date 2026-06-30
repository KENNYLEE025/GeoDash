#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Vec3.hpp"


constexpr float GD_UNITS_PER_TILE = 30.f;

// General Helper Functions
AABB2 GetPlayerRegularBoundsFromPosition(Vec2 const& position);
AABB2 GetPlayerPlatformBoundsFromPosition(Vec2 const& position);
Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords);
AABB2 GetWorldHitboxCoordsFromSprite(AABB2 spriteHitbox, Vec2 position);
