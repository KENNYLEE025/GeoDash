#include "Game/Player.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Game/PlayerProperties.hpp"

//-----------------------------------------------------------------------------------------------
Player::Player(Game* owner)
	: m_owner(owner)
{
	InitializePlayerCamera();
}

//-----------------------------------------------------------------------------------------------
Player::~Player()
{
	ShutdownPlayerCamera();
}

void Player::InitializePlayerCamera()
{
	m_playerViewCamera = new Camera();
	m_playerViewCamera->SetOrthoView(Vec2::ZERO, Vec2(PLAYER_CAMERA_X, PLAYER_CAMERA_Y));
}

void Player::ShutdownPlayerCamera()
{
	delete m_playerViewCamera;
	m_playerViewCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Player::Update(float deltaSeconds)
{
	if (m_isAlive)
	{
		UpdateMovement_Physics(deltaSeconds);
		UpdateMovement_Input(deltaSeconds);
		UpdateMovement_Camera();
	}
	else
	{
		Update_OnEventCrashed(deltaSeconds);
	}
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
void Player::UpdateMovement_Camera()
{
	float playerViewMinX = m_cameraPosition.x - PLAYER_CAMERA_X * 0.5f;
	float playerViewMinY = m_cameraPosition.y - PLAYER_CAMERA_Y * 0.5f;
	float playerViewMaxX = m_cameraPosition.x + PLAYER_CAMERA_X * 0.5f;
	float playerViewMaxY = m_cameraPosition.y + PLAYER_CAMERA_Y * 0.5f;

	Vec2 viewMins = Vec2(playerViewMinX, playerViewMinY);
	Vec2 viewMaxs = Vec2(playerViewMaxX, playerViewMaxY);

	m_playerViewCamera->SetOrthoView(viewMins, viewMaxs);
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
void Player::Update_OnEventCrashed(float deltaSeconds)
{
	m_crashTimerElapsedSeconds += deltaSeconds;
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
