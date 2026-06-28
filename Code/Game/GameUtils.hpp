#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Vec3.hpp"


constexpr float GD_UNITS_PER_TILE = 30.f;

// General Helper Functions
AABB2 GetPlayerBoundsFromPosition(Vec2 const& position);
Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords);
