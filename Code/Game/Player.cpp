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
		UpdateMovement_Input(deltaSeconds);
		UpdateMovement_Physics(deltaSeconds);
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
	

	m_deltaX = m_cubeCurrentPosition.x - m_cubePreviousPosition.x;
	m_deltaY = m_cubeCurrentPosition.y - m_cubePreviousPosition.y;

	m_cubePreviousPosition = m_cubeCurrentPosition;
	m_cubeCurrentPosition = Vec2(m_cameraPosition.x, m_cubeCurrentPosition.y);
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
		m_cubeCurrentPosition += m_cubeVelocity * deltaSeconds; 
	} 
	
	if (m_cubeCurrentPosition.y <= 15.f) 
	{ 
		m_cubeCurrentPosition.y = 15.f; 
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

//-------------------------------------------------------------------------
void Player::OnEvent_CubePlatformCollision(GDObject* platform)
{
	if (platform->m_objectID != 1)	return;

	float halfCubeHitbox = 15.f;

	AABB2 currentPlayerBox = GetPlayerBoundsFromPosition(m_cubeCurrentPosition);
	AABB2 previousPlayerBox = GetPlayerBoundsFromPosition(m_cubePreviousPosition);
	AABB2 platformBox = platform->m_hitbox;

	float currentPlayerLeft		= currentPlayerBox.m_mins.x;
	float currentPlayerRight	= currentPlayerBox.m_maxs.x;
	float currentPlayerTop		= currentPlayerBox.m_maxs.y;
	float currentPlayerBottom	= currentPlayerBox.m_mins.y;

	float previousPlayerLeft	= previousPlayerBox.m_mins.x;
	float previousPlayerRight	= previousPlayerBox.m_maxs.x;
	float previousPlayerTop		= previousPlayerBox.m_maxs.y;
	float previousPlayerBottom	= previousPlayerBox.m_mins.y;

	float platformLeft			= platformBox.m_mins.x;
	float platformRight			= platformBox.m_maxs.x;
	float platformTop			= platformBox.m_maxs.y;
	float platformBottom		= platformBox.m_mins.y;

	// --- Landing on the ground (gravity: down) (IGNORE  XY COLLISIONS)
	if ((currentPlayerBottom < platformTop && previousPlayerBottom > platformTop) || (AbsValue(currentPlayerBottom - platformTop) < 0.00001f))
	{
		if (m_isGravityReversed)
		{
			
			m_isAlive = false;
			return;
		}
		m_cubeVelocity = Vec2(m_cubeVelocity.x, 0.f);
		m_isGrounded = true;
		m_cubeCurrentPosition.y = platformTop + halfCubeHitbox;
		return;
	}
	if ((currentPlayerTop > platformBottom && previousPlayerTop < platformBottom) || (AbsValue(currentPlayerTop - platformBottom) < 0.00001f))
	{
		if (!m_isGravityReversed)
		{
			m_isAlive = false;
			return;
		}
		m_cubeCurrentPosition.y = platformBottom - halfCubeHitbox;
		m_cubeVelocity = Vec2(m_cubeVelocity.x, 0.f);
		m_isGrounded = true;
		return;
	}
	if (currentPlayerRight > platformLeft && previousPlayerRight < platformLeft)
	{
		m_isAlive = false;
		return;
	}
	if (currentPlayerLeft < platformRight && previousPlayerLeft > platformRight)
	{
		m_isAlive = false;
		return;
	}

	// --- Landing on the ground (gravity: up)  (IGNORE  XY COLLISIONS)
	// --- Left side collision 
	// --- Right side collision 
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
	AABB2 cubeBox = GetPlayerBoundsFromPosition(m_cubeCurrentPosition);	
	AddVertsForAABB2D(verts, cubeBox, Rgba8(255, 0, 0, 128));
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
}

//-----------------------------------------------------------------------------------------------
AABB2 Player::GetPlayerBoundsFromPosition(Vec2 const& position) const
{
	float const HALF_DIMENSIONS = 15.f;
	AABB2 cubeBox = AABB2(position.x - HALF_DIMENSIONS, position.y - HALF_DIMENSIONS, position.x + HALF_DIMENSIONS, position.y + HALF_DIMENSIONS);
	return cubeBox;
}