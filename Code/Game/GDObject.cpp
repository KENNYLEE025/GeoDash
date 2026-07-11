#include "Game/GDObject.hpp"

#include <cmath>
//-----------------------------------------------------------------------------------------------
GDObject::GDObject(int objectID, Vec2 const& gdPosition, float rotation, bool flipX, bool flipY)
{
	m_objectID = objectID;
	m_gdPosition = gdPosition;
	m_canNoLongerActivate = false;
	
	m_rotation = fmodf(rotation, 360.f);
	if (m_rotation < 0.f)
	{
		m_rotation += 360.f;
	}

	m_flipX = flipX;
	m_flipY = flipY;
}