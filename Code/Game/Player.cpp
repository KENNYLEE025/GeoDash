#include "Game/Player.hpp"

#include "Game/GameUtils.hpp"
#include "Game/PlayerProperties.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-----------------------------------------------------------------------------------------------
Player::Player(Game* owner)
	: m_owner(owner)
{
	InitializePlayerCamera();
	ResetPlayerPosition();
	InitializePlayerTexture();
}

//-----------------------------------------------------------------------------------------------
Player::~Player()
{
	ShutdownPlayerCamera();
}

//-----------------------------------------------------------------------------------------------
void Player::InitializePlayerTexture()
{
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Textures/player_01_001.png");
}

//-----------------------------------------------------------------------------------------------
void Player::InitializePlayerCamera()
{
	m_playerViewCamera = new Camera();
	m_playerViewCamera->SetOrthoView(Vec2::ZERO, Vec2(PLAYER_CAMERA_X, PLAYER_CAMERA_Y));
}

//-----------------------------------------------------------------------------------------------
void Player::ShutdownPlayerCamera()
{
	delete m_playerViewCamera;
	m_playerViewCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Player::ResetPlayerPosition()
{
	m_cubeCurrentPosition = Vec2(0.f, 15.f);
	m_cubePreviousPosition = Vec2(0.f, 15.f);
	m_physicsHitbox = AABB2(Vec2::ZERO, Vec2(30.f, 30.f));
	m_orientedHitbox = OBB2(m_cubeCurrentPosition, Vec2(0.f, 1.f), Vec2(15.f, 15.f));
}

//-----------------------------------------------------------------------------------------------
void Player::Update(float deltaSeconds)
{
	m_playerTimer += deltaSeconds;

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
	Update_PlayerVisuals();
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_Input(float deltaSeconds)
{
	if (m_autoHorizontalMovement)
	{
		m_cameraPosition.x += CUBE_DEFAULT_SPEED * deltaSeconds;
	}
	else
	{
		if (g_engine->m_input->isKeyDown('A'))
		{
			m_cameraPosition.x -= CUBE_DEFAULT_SPEED * deltaSeconds;
		}
		if (g_engine->m_input->isKeyDown('D'))
		{
			m_cameraPosition.x += CUBE_DEFAULT_SPEED * deltaSeconds;
		}
	}
	
	if ((g_engine->m_input->isKeyDown(' ') || g_engine->m_input->isKeyDown(KEYCODE_LEFT_MOUSE_BUTTON) || g_engine->m_input->isKeyDown(KEYCODE_UPARROW)) && m_isGrounded)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -PLAYER_DEFAULT_JUMP_FORCE : PLAYER_DEFAULT_JUMP_FORCE;
 		m_isGrounded = false;
	}

	m_cubePreviousPosition = m_cubeCurrentPosition;
	m_cubeCurrentPosition = Vec2(m_cameraPosition.x, m_cubeCurrentPosition.y);

	m_orientedHitbox.m_center = m_cubeCurrentPosition;
}

//-----------------------------------------------------------------------------------------------
void Player::Update_PlayerVisuals()
{
	if (g_engine->m_input->wasKeyJustPressed('T'))
	{
		m_canToggleTextures = !m_canToggleTextures;
	}
	if (g_engine->m_input->wasKeyJustPressed('H'))
	{
		m_canToggleHitboxes = !m_canToggleHitboxes;
	}
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_Camera()
{
	float cameraOffsetX = PLAYER_CAMERA_X * .25f;

	float playerViewMinX = m_cameraPosition.x - PLAYER_CAMERA_X * 0.5f + cameraOffsetX;
	float playerViewMaxX = m_cameraPosition.x + PLAYER_CAMERA_X * 0.5f + cameraOffsetX;
	
	float playerViewMinY = m_cameraPosition.y - PLAYER_CAMERA_Y * 0.5f;
	float playerViewMaxY = m_cameraPosition.y + PLAYER_CAMERA_Y * 0.5f;

	float cameraDeadZoneMinY = playerViewMinY + PLAYER_CAMERA_Y * MIN_CAMERA_Y_POSITION_FACTOR;
	float cameraDeadZoneMaxY = playerViewMinY + PLAYER_CAMERA_Y * MAX_CAMERA_Y_POSITION_FACTOR;

	if (m_cubeCurrentPosition.y < cameraDeadZoneMinY)
	{
		float pushAmountY = m_cubeCurrentPosition.y - cameraDeadZoneMinY;
		m_cameraPosition.y += pushAmountY;
	}
	else if (m_cubeCurrentPosition.y > cameraDeadZoneMaxY)
	{
		float pushAmountY = m_cubeCurrentPosition.y - cameraDeadZoneMaxY;
		m_cameraPosition.y += pushAmountY;
	}

	playerViewMinY = m_cameraPosition.y - PLAYER_CAMERA_Y * 0.5f;
	playerViewMaxY = m_cameraPosition.y + PLAYER_CAMERA_Y * 0.5f;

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
	else
	{
		normalizedGravityAcceleration.y = 1.f; 
	}
	
	Vec2 iBasis = m_orientedHitbox.m_iBasisNormal;
	float iBasisAngle = Atan2Degrees(iBasis.y, iBasis.x);
	
	if (!m_isGrounded) 
	{ 
		// Red hitbox
		m_cubeVelocity += normalizedGravityAcceleration * PLAYER_GRAVITY_ACCELERATION * deltaSeconds;
		
		if (m_cubeVelocity.y < MAX_PLAYER_Y_SPEED && m_isGravityReversed)
		{
			m_cubeVelocity.y = MAX_PLAYER_Y_SPEED;
		}
		
		m_cubeCurrentPosition += m_cubeVelocity * deltaSeconds; 

		// Yellow + Cosmetic Hitbox
		if (!m_isGravityReversed)
		{
			iBasisAngle -= CUBE_ANGULAR_VELOCITY * deltaSeconds;
		}
		else
		{
			iBasisAngle += CUBE_ANGULAR_VELOCITY * deltaSeconds;
		}
		m_orientedHitbox.m_iBasisNormal = Vec2::MakeFromPolarDegrees(iBasisAngle, 1.f);
	} 
	else
	{
		float targetAngle = CalculateNearestQuadrantDegrees(iBasisAngle);
		float angleDiff = GetShortestAngularDispDegrees(iBasisAngle, targetAngle);
		float maxTurnThisFrame = CUBE_ANGULAR_VELOCITY * deltaSeconds;
		float turnThisFrame = GetClamped(angleDiff, -maxTurnThisFrame, maxTurnThisFrame);
		float newAngle = iBasisAngle + turnThisFrame;

		if (AbsValue(angleDiff) <= maxTurnThisFrame)
		{
			newAngle = targetAngle;
		}

		m_orientedHitbox.m_iBasisNormal = Vec2::MakeFromPolarDegrees(newAngle, 1.f);
	}
	
	// Ground check to only ground the player when they are falling into the ground (nonzero velocity resets to zero)
	if (!m_isGravityReversed)
	{
		if (m_cubeCurrentPosition.y <= 15.f)
		{
			m_cubeCurrentPosition.y = 15.f;

			if (m_cubeVelocity.y <= 0.f)
			{
				m_cubeVelocity.y = 0.f;
				m_isGrounded = true;
			}
			else
			{
				m_isGrounded = false;
			}
		}
		else
		{
			m_isGrounded = false;
		}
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
	float halfCubeHitbox = 15.f;

	AABB2 currentPlayerBox = GetPlayerBoundsFromPosition(m_cubeCurrentPosition);
	AABB2 previousPlayerBox = GetPlayerBoundsFromPosition(m_cubePreviousPosition);
	Vec2 platformPosition = platform->m_gdPosition;

	AABB2 platformHitbox = AABB2(platformPosition - Vec2(15.f, 15.f), platformPosition + Vec2(15.f, 15.f));
	AABB2 currentPlatformCollisionHitbox = AABB2(Vec2(m_cubeCurrentPosition - Vec2(4.f, 4.f)), (Vec2(m_cubeCurrentPosition + Vec2(4.f, 4.f))));
	if (DoAABBsOverlap2D(currentPlatformCollisionHitbox, platformHitbox))
	{
		m_isAlive = false;
		return;
	}

	float currentPlayerTop = currentPlayerBox.m_maxs.y;
	float currentPlayerBottom = currentPlayerBox.m_mins.y;

	float previousPlayerTop = previousPlayerBox.m_maxs.y;
	float previousPlayerBottom = previousPlayerBox.m_mins.y;

	float platformTop = platformHitbox.m_maxs.y;
	float platformBottom = platformHitbox.m_mins.y;

	// --- Landing on the ground (gravity: down)
	if ((currentPlayerBottom < platformTop && previousPlayerBottom > platformTop) || (AbsValue(currentPlayerBottom - platformTop) < 0.00001f) && !m_isGravityReversed)
	{
		m_cubeVelocity = Vec2(m_cubeVelocity.x, 0.f);
		m_isGrounded = true;
		m_cubeCurrentPosition.y = platformTop + halfCubeHitbox;
		return;
	}
	// --- Landing on the ceiling (gravity: up)
	if ((currentPlayerTop > platformBottom && previousPlayerTop < platformBottom) || (AbsValue(currentPlayerTop - platformBottom) < 0.00001f) && m_isGravityReversed)
	{
		m_cubeCurrentPosition.y = platformBottom - halfCubeHitbox;
		m_cubeVelocity = Vec2(m_cubeVelocity.x, 0.f);
		m_isGrounded = true;
		return;
	}
}

//-----------------------------------------------------------------------------------------------
void Player::OnEvent_RingOverlap(GDObject* ring)
{
	if (!g_engine->m_input->wasKeyJustPressed(KEYCODE_LEFT_MOUSE_BUTTON))	return;

	if (ring->m_objectID == 36)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -YELLOW_RING_JUMP_FORCE : YELLOW_RING_JUMP_FORCE;
	}
	if (ring->m_objectID == 84)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -BLUE_RING_JUMP_FORCE : BLUE_RING_JUMP_FORCE;
		m_isGravityReversed = !m_isGravityReversed;
	}	
	ring->m_canNoLongerActivate = true;
}

//-----------------------------------------------------------------------------------------------
void Player::OnEvent_PadOverlap(GDObject* pad)
{
	if (pad->m_objectID == 35)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -YELLOW_PAD_JUMP_FORCE : YELLOW_PAD_JUMP_FORCE;
	}
	if (pad->m_objectID == 67)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -BLUE_PAD_JUMP_FORCE : BLUE_PAD_JUMP_FORCE;
		m_isGravityReversed = !m_isGravityReversed;
	}
	pad->m_canNoLongerActivate = true;
}

//-----------------------------------------------------------------------------------------------
void Player::Render() const
{
	if (m_canToggleTextures)	Render_CubeTexture();
	if (m_canToggleHitboxes)	Render_CubeHitboxes();
	RenderUI();
}

//-----------------------------------------------------------------------------------------------
void Player::RenderUI() const
{

}

//-----------------------------------------------------------------------------------------------
void Player::Render_CubeTexture() const
{
	std::vector<Vertex> verts;
	AddVertsForOBB2D(verts, m_orientedHitbox, Rgba8::WHITE);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
	g_engine->m_renderer->BindTexture(m_texture);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());

}

//-----------------------------------------------------------------------------------------------
void Player::Render_CubeHitboxes() const
{
	std::vector<Vertex> verts;
	AABB2 cubeBox = GetPlayerBoundsFromPosition(m_cubeCurrentPosition);
	AddVertsForAABB2D(verts, cubeBox, Rgba8(255, 0, 0, 128));
	
	AABB2 collisionBox = AABB2(Vec2(m_cubeCurrentPosition - Vec2(4.f, 4.f)), (Vec2(m_cubeCurrentPosition + Vec2(4.f, 4.f))));
	AddVertsForAABB2D(verts, collisionBox, Rgba8(0, 0, 255, 128));

	AddVertsForOBB2D(verts, m_orientedHitbox, Rgba8::YELLOW);

	AddVertsForLineSegment2D(verts, m_cubeCurrentPosition, m_cubeCurrentPosition + m_orientedHitbox.m_iBasisNormal * 15.f, 2.f, Rgba8::WHITE);
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
}

//-----------------------------------------------------------------------------------------------
float Player::CalculateNearestQuadrantDegrees(float degrees)
{
	float normalizedDegrees = degrees;

	while (normalizedDegrees < 0.f)
	{
		normalizedDegrees += 360.f;
	}
	while (normalizedDegrees >= 360.f)
	{
		normalizedDegrees -= 360.f;
	}

	if (normalizedDegrees >= 315.f || normalizedDegrees < 45.f)
	{
		return 0.f;
	}
	if (normalizedDegrees >= 45.f && normalizedDegrees < 135.f)
	{
		return 90.f;
	}
	if (normalizedDegrees >= 135.f && normalizedDegrees < 225.f)
	{
		return 180.f;
	}
	return 270.f;
}