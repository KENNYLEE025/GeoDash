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
	LevelProperties* levelProperty = m_owner->m_levelHandler->m_levelProperties;

	if (m_cubeCurrentPosition.x > levelProperty->m_finishedPositionX)
	{
		m_isLevelComplete = true;
	}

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
	Update_LevelProgression();
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_Input(float deltaSeconds)
{
	if (m_canAutoScroll)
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

//------------------------------------------------------------------------------------------------
void Player::Update_LevelProgression()
{
	LevelProperties* levelProperty = m_owner->m_levelHandler->m_levelProperties;
	m_playerProgressPercentage = (m_cubeCurrentPosition.x / levelProperty->m_finishedPositionX) * 100.f;
	m_playerProgressPercentage = GetClamped(m_playerProgressPercentage, 0.f, 100.f);
}

//------------------------------------------------------------------------------------------------
void Player::Update_OnEventCrashed(float deltaSeconds)
{
	m_crashTimerElapsedSeconds += deltaSeconds;
}

//------------------------------------------------------------------------------------------------
void Player::OnEvent_CubePlatformCollision(AABB2 playerHitbox, AABB2 objectHitbox)
{
	AABB2 previousPlayerHitbox = GetPlayerRegularBoundsFromPosition(m_cubePreviousPosition);
	AABB2 previousPlatformCollisionHitbox = GetPlayerPlatformBoundsFromPosition(m_cubePreviousPosition);

	AABB2 currentPlatformCollisionHitbox = GetPlayerPlatformBoundsFromPosition(m_cubeCurrentPosition);
	
	float currentPlayerTop = playerHitbox.m_maxs.y;
	float currentPlayerBottom = playerHitbox.m_mins.y;

	float previousPlayerTop = previousPlayerHitbox.m_maxs.y;
	float previousPlayerBottom = previousPlayerHitbox.m_mins.y;

	float platformTop = objectHitbox.m_maxs.y;
	float platformBottom = objectHitbox.m_mins.y;

	float playerHalfHitboxY = (playerHitbox.m_maxs.y - playerHitbox.m_mins.y) * 0.5f;

	float playerToGroundTolerance = 1.0f;

	if (!m_isGravityReversed)
	{
		bool didCrossPlatformTop = previousPlayerBottom >= platformTop && currentPlayerBottom <= platformTop;
		
		//Is the player’s top side close enough to the underside of the platform, and is the player moving upward into it or staying still?
		bool isRestingOnPlatformTop = AbsValue(currentPlayerBottom - platformTop) <= playerToGroundTolerance && m_cubeVelocity.y <= 0.f;

		if (didCrossPlatformTop || isRestingOnPlatformTop)
		{
			m_cubeCurrentPosition.y = platformTop + playerHalfHitboxY;
			m_orientedHitbox.m_center = m_cubeCurrentPosition;
			m_cubeVelocity.y = 0.f;
			m_isGrounded = true;
			return;
		}
	}

	// --- Landing on the ceiling/platform bottom (gravity: up)
	if (m_isGravityReversed)
	{
		bool didCrossPlatformBottom = previousPlayerTop <= platformBottom && currentPlayerTop >= platformBottom;
		
		//Is the player’s bottom side close enough to the top side of the platform, and is the player moving downward into it or staying still?
		bool isRestingOnPlatformBottom = AbsValue(currentPlayerTop - platformBottom) <= playerToGroundTolerance && m_cubeVelocity.y >= 0.f;

		if (didCrossPlatformBottom || isRestingOnPlatformBottom)
		{
			m_cubeCurrentPosition.y = platformBottom - playerHalfHitboxY;
			m_orientedHitbox.m_center = m_cubeCurrentPosition;
			m_cubeVelocity.y = 0.f;
			m_isGrounded = true;
			return;
		}
	}

	if (DoAABBsOverlap2D(currentPlatformCollisionHitbox, objectHitbox))
	{
		m_isAlive = false;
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
		m_isGrounded = false;
	}
	if (pad->m_objectID == 67)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -BLUE_PAD_JUMP_FORCE : BLUE_PAD_JUMP_FORCE;
		m_isGravityReversed = !m_isGravityReversed;
		m_isGrounded = false;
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
	AABB2 cubeBox = GetPlayerRegularBoundsFromPosition(m_cubeCurrentPosition);
	AddVertsForAABB2D(verts, cubeBox, Rgba8(255, 0, 0, 128));
	
	AABB2 collisionBox = GetPlayerPlatformBoundsFromPosition(m_cubeCurrentPosition);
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