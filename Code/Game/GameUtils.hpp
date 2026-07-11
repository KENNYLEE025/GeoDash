#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Vec3.hpp"

constexpr float FIXED_PHYSICS_TIMESTEP = 1.f / 240.f;
constexpr float GD_UNITS_PER_TILE = 30.f;

// General Helper Functions
AABB2 GetPlayerRegularBoundsFromPosition(Vec2 const& position);
AABB2 GetPlayerPlatformBoundsFromPosition(Vec2 const& position);
Vec2 ConvertTileCoordsToGDCoords(Vec2 tileCoords);
AABB2 GetWorldHitboxCoordsFromSprite(AABB2 spriteHitbox, Vec2 position);

// Object Rotation Helper Functions
float GetNormalizedRotation90(float rotationDegrees);
Vec2 RotateLocalPointAroundCenter90(Vec2 const& localPoint, float rotationDegrees);

// X and Y Axis Helper Functions
Vec2 FlipLocalPointAroundCenter(Vec2 const& localPoint, bool flipX, bool flipY);

AABB2 GetTransformedWorldAABBFromLocalBox(Vec2 const& worldCenter, AABB2 const& localBox, float rotationDegrees, bool flipX, bool flipY);