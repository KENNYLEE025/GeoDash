#include "Game/Player.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Game/PlayerProperties.hpp"

//-----------------------------------------------------------------------------------------------
Player::Player(Game* owner)
	: m_owner(owner)
{

}

//-----------------------------------------------------------------------------------------------
Player::~Player()
{
}

void Player::Update(float deltaSeconds)
{
	UpdateMovement_Physics(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_Input(float deltaSeconds)
{
	if (g_engine->m_input->isKeyDown('A'))
	{
		m_cameraPosition.x -= CUBE_DEFAULT_SPEED * deltaSeconds;
	}
	if (g_engine->m_input->isKeyDown('D'))
	{
		m_cameraPosition.x += CUBE_DEFAULT_SPEED * deltaSeconds;
	}
	if (g_engine->m_input->isKeyDown(' ') && m_isGrounded)
	{
		m_cubeVelocity.y = PLAYER_DEFAULT_JUMP_FORCE;
 		m_isGrounded = false;
	}
	m_cubePosition = Vec2(m_cameraPosition.x, m_cubePosition.y);
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_Physics(float deltaSeconds)
{
	Vec2 normalizedGravityAcceleration = Vec2::ZERO; 
	if (!m_isGravityReversed) 
	{ 
		normalizedGravityAcceleration.y = -1.f; 
	} 
	
	if (!m_isGrounded) 
	{ 
		m_cubeVelocity += normalizedGravityAcceleration * PLAYER_GRAVITY_ACCELERATION * deltaSeconds;
		m_cubePosition += m_cubeVelocity * deltaSeconds; 
	} 
	
	if (m_cubePosition.y <= 15.f) 
	{ 
		m_cubePosition.y = 15.f; 
		m_isGrounded = true; 
	} 
	else 
	{
		m_isGrounded = false; 
	}
}

//-----------------------------------------------------------------------------------------------
void Player::Render() const
{
	RenderCube();
}

//-----------------------------------------------------------------------------------------------
void Player::RenderCube() const
{
	std::vector<Vertex> verts;
	float const HALF_DIMENSIONS = 15.f;
	AABB2 cubeBox = AABB2(m_cubePosition.x - HALF_DIMENSIONS, m_cubePosition.y - HALF_DIMENSIONS, m_cubePosition.x + HALF_DIMENSIONS, m_cubePosition.y + HALF_DIMENSIONS);
	AddVertsForAABB2D(verts, cubeBox, Rgba8(255, 0, 0, 128));
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
}
