#include "Game/GDObject.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
GDObject::GDObject(int objectID, Vec2 const& gdTilePosition)
{
	m_objectID = objectID;
	m_gdPosition = gdTilePosition;
}