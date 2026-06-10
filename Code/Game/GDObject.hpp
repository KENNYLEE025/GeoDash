#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class GDObject
{
public:
	GDObject();
	~GDObject();

	void Update(float deltaSeconds);
	void Render() const;

public:
	unsigned int m_objectID = 0;
	Vec2 m_position = Vec2::ZERO;
	Rgba8 m_color = Rgba8::DARK_RED;
};