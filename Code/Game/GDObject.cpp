#include "Game/GDObject.hpp"

//-----------------------------------------------------------------------------------------------
GDObject::GDObject(int objectID, Vec2 const& gdPosition)
{
	m_objectID = objectID;
	m_gdPosition = gdPosition;
	m_canNoLongerActivate = false;
}