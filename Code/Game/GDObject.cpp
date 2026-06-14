#include "Game/GDObject.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
GDObject::GDObject()
{
	m_position = Vec2(300.f, 15);

	float cornerOffset = 15.f;
	AABB2 hitbox;
	hitbox.m_mins.x = m_position.x - cornerOffset;
	hitbox.m_mins.y = m_position.y - cornerOffset;
	hitbox.m_maxs.x = m_position.x + cornerOffset;
	hitbox.m_maxs.y = m_position.y + cornerOffset;

	m_hitbox = hitbox;
	m_objectID = 216;
}

//-----------------------------------------------------------------------------------------------
GDObject::GDObject(int id, Vec2 position, Rgba8 color)
{
	m_objectID = id;
	m_position = position;
	m_color = color;

	float cornerOffset = 15.f;

	AABB2 hitbox;
	hitbox.m_mins.x = m_position.x - cornerOffset;
	hitbox.m_mins.y = m_position.y - cornerOffset;
	hitbox.m_maxs.x = m_position.x + cornerOffset;
	hitbox.m_maxs.y = m_position.y + cornerOffset;

	m_hitbox = hitbox;
}

//-----------------------------------------------------------------------------------------------
GDObject::~GDObject()
{
}

//-----------------------------------------------------------------------------------------------
void GDObject::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void GDObject::Render() const
{
	std::vector<Vertex> verts;

	AddVertsForAABB2D(verts, m_hitbox, m_color);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}