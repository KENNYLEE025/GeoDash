#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class GDObject
{
public:
	GDObject();
	GDObject(int id, Vec2 position, Rgba8 color);
	~GDObject();

	void Update(float deltaSeconds);
	void Render() const;

public:
	unsigned int m_objectID = 0;
	AABB2 m_hitbox = AABB2::ZERO_TO_ONE;
	Vec2 m_position = Vec2::ZERO;
	Rgba8 m_color = Rgba8::DARK_RED;
};