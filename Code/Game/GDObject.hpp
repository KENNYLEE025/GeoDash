#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class GDObject
{
public:
	GDObject() = default;
	GDObject(int objectID, Vec2 const& gdPosition);
	~GDObject() = default;

public:
	unsigned int m_objectID = 0;
	Vec2 m_gdPosition = Vec2::ZERO;
	bool m_canNoLongerActivate = false;
};