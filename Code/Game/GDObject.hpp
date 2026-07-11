#pragma once

#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class GDObject
{
public:
	GDObject() = default;
	GDObject(int objectID, Vec2 const& gdPosition, float rotation, bool flipX, bool flipY);
	~GDObject() = default;

public:
	unsigned int m_objectID = 0;
	Vec2 m_gdPosition = Vec2::ZERO;
	float m_rotation = 0.f;
	bool m_flipX = false;
	bool m_flipY = false;

	bool m_canNoLongerActivate = false;
};