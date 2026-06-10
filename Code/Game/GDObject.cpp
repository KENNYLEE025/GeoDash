#include "Game/GDObject.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
GDObject::GDObject()
{
	m_position = Vec2(60, 15);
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

	float cornerOffset = 15.f;

	AABB2 hitbox;
	hitbox.m_mins.x	= m_position.x - cornerOffset;
	hitbox.m_mins.y	= m_position.y - cornerOffset;
	hitbox.m_maxs.x	= m_position.x + cornerOffset;
	hitbox.m_maxs.y = m_position.y + cornerOffset;

	AddVertsForAABB2D(verts, hitbox, m_color);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}