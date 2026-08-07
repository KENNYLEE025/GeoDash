#include "Game/Player.hpp"

#include "Game/GameUtils.hpp"
#include "Game/PlayerProperties.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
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

	m_owner->m_gameplayStatsOnLevel.m_attemptCount++;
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

	UpdateJumpInput();

	int activeLevelIndex = (int)m_owner->m_levelSelection;
	LevelProperties* levelProperty = m_owner->m_levelHandler[activeLevelIndex]->m_levelProperties;

	if (m_cubeCurrentPosition.x > levelProperty->m_finishedPositionX)
	{
		m_isLevelComplete = true;
	}

	if (m_isAlive)
	{
		UpdateMovement_HorizontalInput(deltaSeconds);
		UpdateMovement_Physics(deltaSeconds);
		UpdateMovement_Camera();
		m_owner->m_gameplayStatsOnLevel.m_levelTimer += deltaSeconds;
	}
	else
	{
		Update_OnEventCrashed(deltaSeconds);
	}
	Update_PlayerVisuals();
	Update_LevelProgression();
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement_HorizontalInput(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	if (m_canAutoScroll)
	{
		m_currentHorizontalSpeed = m_horizontalSpeedFactor;
	}
	else
	{
		m_currentHorizontalSpeed = 0.f;

		if (g_engine->m_input->IsKeyDown('A'))
		{
			m_currentHorizontalSpeed -= m_horizontalSpeedFactor;
		}

		if (g_engine->m_input->IsKeyDown('D'))
		{
			m_currentHorizontalSpeed += m_horizontalSpeedFactor;
		}
	}
}
//-----------------------------------------------------------------------------------------------
void Player::Update_PlayerVisuals()
{
	if (g_engine->m_input->WasKeyJustPressed('T'))
	{
		m_canToggleTexture = !m_canToggleTexture;
	}
	if (g_engine->m_input->WasKeyJustPressed('H'))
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
void Player::UpdateMovement_PhysicsFixedTimestep(float fixedDeltaSeconds)
{
	m_physicsStepIndex++;
	m_wasGroundedAtStartOfPhysicsStep = m_isGrounded;
	m_cubePreviousPosition = m_cubeCurrentPosition;
	m_cameraPosition.x += m_currentHorizontalSpeed * fixedDeltaSeconds;
	m_cubeCurrentPosition.x = m_cameraPosition.x;

	float gravityDirection = m_isGravityReversed ? 1.f : -1.f;

	Vec2 iBasis = m_orientedHitbox.m_iBasisNormal;
	float iBasisAngle = Atan2Degrees(iBasis.y, iBasis.x);

	if (!m_isGrounded)
	{
		m_cubeVelocity.y += gravityDirection * PLAYER_GRAVITY_ACCELERATION * fixedDeltaSeconds;
		float maxFallSpeedMagnitude = -MAX_PLAYER_Y_SPEED;

		if (!m_isGravityReversed)
		{
			if (m_cubeVelocity.y < -maxFallSpeedMagnitude)
			{
				m_cubeVelocity.y = -maxFallSpeedMagnitude;
			}
		}
		else
		{
			if (m_cubeVelocity.y > maxFallSpeedMagnitude)
			{
				m_cubeVelocity.y = maxFallSpeedMagnitude;
			}
		}

		m_cubeCurrentPosition.y += m_cubeVelocity.y * fixedDeltaSeconds;

		UpdateMovement_PlayerAirborneRotation(iBasisAngle, fixedDeltaSeconds);
	}
	else
	{
		UpdateMovement_PlayerGroundedRotation(iBasisAngle, fixedDeltaSeconds);
	}

	ResolveGroundCollision();

	m_orientedHitbox.m_center = m_cubeCurrentPosition;
}

void Player::UpdateMovement_Physics(float deltaSeconds)
{
	int maxPhysicsStepsPerFrame = 16;
	float maxAccumulatedTime = FIXED_PHYSICS_TIMESTEP * maxPhysicsStepsPerFrame;

	m_physicsAccumulator += deltaSeconds;
	m_physicsAccumulator = GetClamped(m_physicsAccumulator, 0.f, maxAccumulatedTime);

	int numPhysicsSteps = 0;

	if (g_engine->m_input->WasKeyJustPressed('I'))
	{
		m_isInvincible = !m_isInvincible;
	}

	while (m_physicsAccumulator >= FIXED_PHYSICS_TIMESTEP && numPhysicsSteps < maxPhysicsStepsPerFrame)
	{
		UpdateMovement_PhysicsFixedTimestep(FIXED_PHYSICS_TIMESTEP);

		// Check platforms, pads, rings, and hazards after this exact movement step.
		int activeLevelIndex = (int)m_owner->m_levelSelection;
		m_owner->m_levelHandler[activeLevelIndex]->CheckPlayerCollision(this);

		// Collision-triggered jump objects get priority over a normal ground jump.
		// If no ring or pad consumed the click, a held input can still start the ground jump here.
		if (m_isAlive && !m_isLevelComplete)
		{
			TryStartGroundJump();
		}

		m_physicsAccumulator -= FIXED_PHYSICS_TIMESTEP;
		numPhysicsSteps++;

		if (!m_isAlive || m_isLevelComplete)		break;
	}
}

//------------------------------------------------------------------------------------------------
void Player::UpdateMovement_PlayerAirborneRotation(float iBasisAngle, float deltaSeconds)
{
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

//------------------------------------------------------------------------------------------------
void Player::UpdateMovement_PlayerGroundedRotation(float iBasisAngle, float deltaSeconds)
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

//------------------------------------------------------------------------------------------------
void Player::ResolveGroundCollision()
{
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
	int activeLevelIndex = (int)m_owner->m_levelSelection;
	LevelProperties* levelProperty = m_owner->m_levelHandler[activeLevelIndex]->m_levelProperties;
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
	AABB2 currentPlatformCollisionHitbox = GetPlayerPlatformBoundsFromPosition(m_cubeCurrentPosition);

	float currentPlayerTop = playerHitbox.m_maxs.y;
	float currentPlayerBottom = playerHitbox.m_mins.y;

	float previousPlayerTop = previousPlayerHitbox.m_maxs.y;
	float previousPlayerBottom = previousPlayerHitbox.m_mins.y;

	float platformTop = objectHitbox.m_maxs.y;
	float platformBottom = objectHitbox.m_mins.y;

	float playerHalfHitboxY = (playerHitbox.m_maxs.y - playerHitbox.m_mins.y) * 0.5f;

	float playerToGroundTolerance = 0.25f;

	if (!m_isGravityReversed)
	{
		bool didCrossPlatformTop = previousPlayerBottom >= platformTop
			&& currentPlayerBottom <= platformTop
			&& m_cubeVelocity.y <= 0.f;

		bool isMaintainingPlatformSupport = m_wasGroundedAtStartOfPhysicsStep
			&& AbsValue(currentPlayerBottom - platformTop)
			<= playerToGroundTolerance
			&& m_cubeVelocity.y <= 0.f;

		if (didCrossPlatformTop || isMaintainingPlatformSupport)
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
		bool didCrossPlatformBottom = previousPlayerTop <= platformBottom
			&& currentPlayerTop >= platformBottom
			&& m_cubeVelocity.y >= 0.f;

		bool isMaintainingCeilingSupport = m_wasGroundedAtStartOfPhysicsStep
			&& AbsValue(currentPlayerTop - platformBottom)
			<= playerToGroundTolerance
			&& m_cubeVelocity.y >= 0.f;

		if (didCrossPlatformBottom || isMaintainingCeilingSupport)
		{
			m_cubeCurrentPosition.y = platformBottom - playerHalfHitboxY;
			m_orientedHitbox.m_center = m_cubeCurrentPosition;
			m_cubeVelocity.y = 0.f;
			m_isGrounded = true;
			return;
		}
	}

	if (DoAABBsOverlap2D(currentPlatformCollisionHitbox, objectHitbox) && !m_isInvincible)
	{
		m_isAlive = false;
		return;
	}
}

//-----------------------------------------------------------------------------------------------
void Player::OnEvent_RingOverlap(GDObject* ring)
{
	if (!ring)							return;
	if (ring->m_canNoLongerActivate)	return;
	if (!TryConsumeBufferedRingInput())	return;

	if (ring->m_objectID == 36)		// Yellow ring
	{	
		m_cubeVelocity.y = m_isGravityReversed ? -YELLOW_RING_JUMP_FORCE : YELLOW_RING_JUMP_FORCE;
		m_owner->m_gameplayStatsOnLevel.m_jumpCount++;
		m_isGrounded = false;
	}
	else if (ring->m_objectID == 84)	// Blue ring
	{

		m_cubeVelocity.y = m_isGravityReversed ? -BLUE_RING_JUMP_FORCE : BLUE_RING_JUMP_FORCE;
		m_isGravityReversed = !m_isGravityReversed;
		m_owner->m_gameplayStatsOnLevel.m_jumpCount++;
		m_isGrounded = false;
	}
	else if (ring->m_objectID == 141)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -PINK_RING_JUMP_FORCE : PINK_RING_JUMP_FORCE;
		m_owner->m_gameplayStatsOnLevel.m_jumpCount++;
		m_isGrounded = false;
	}
	else		// Unknown ring type; do not consume the object.
	{
		return;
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
	if (pad->m_objectID == 140)
	{
		m_cubeVelocity.y = m_isGravityReversed ? -PINK_PAD_JUMP_FORCE : PINK_PAD_JUMP_FORCE;
		m_isGrounded = false;
	}
	pad->m_canNoLongerActivate = true;
}

//-----------------------------------------------------------------------------------------------
void Player::OnEvent_SpeedPortalOverlap(GDObject* speedObject)
{
	if (speedObject->m_objectID == 200)
	{
		m_horizontalSpeedFactor = SPEED_0_5X;
	}
	else if (speedObject->m_objectID == 201)
	{
		m_horizontalSpeedFactor = SPEED_1X;
	}
	else if (speedObject->m_objectID == 202)
	{
		m_horizontalSpeedFactor = SPEED_2X;
	}
	else if (speedObject->m_objectID == 203)
	{
		m_horizontalSpeedFactor = SPEED_3X;
	}
	else if (speedObject->m_objectID == 1334)
	{
		m_horizontalSpeedFactor = SPEED_4X;
	}
}

//-----------------------------------------------------------------------------------------------
void Player::Render() const
{
	if (m_canToggleTexture)	Render_CubeTexture();
	if (m_canToggleHitboxes)	Render_CubeHitboxes();
	// Render_CubeUpdateBoxes();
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
void Player::Render_CubeUpdateBoxes() const
{
	float updateMinX = m_cubeCurrentPosition.x - 50.f;
	float updateMaxX = m_cubeCurrentPosition.x + 50.f;
	float updateMinY = m_cubeCurrentPosition.y - 50.f;
	float updateMaxY = m_cubeCurrentPosition.y + 50.f;
	AABB2 updateHitbox = AABB2(updateMinX, updateMinY, updateMaxX, updateMaxY);
	std::vector<Vertex> verts;

	AddVertsForAABB2D(verts, updateHitbox, Rgba8::LIME);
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

//-----------------------------------------------------------------------------------------------
bool Player::IsJumpInputDown() const
{
	return g_engine->m_input->IsKeyDown(' ') || g_engine->m_input->IsKeyDown(KEYCODE_LEFT_MOUSE_BUTTON) || g_engine->m_input->IsKeyDown(KEYCODE_UPARROW);
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateJumpInput()
{
	m_wasJumpInputDownLastFrame = m_isJumpInputDown;
	m_isJumpInputDown = IsJumpInputDown();

	bool wasJumpInputJustPressed = m_isJumpInputDown && !m_wasJumpInputDownLastFrame;
	bool wasJumpInputJustReleased = !m_isJumpInputDown && m_wasJumpInputDownLastFrame;

	if (wasJumpInputJustPressed)
	{
		m_isRingInputBuffered = true;
	}

	if (wasJumpInputJustReleased)
	{
		m_isRingInputBuffered = false;
	}
}

//-----------------------------------------------------------------------------------------------
bool Player::TryStartGroundJump()
{
	if (!m_isGrounded)	return false;
	if (!m_isJumpInputDown)	return false;

	int airborneSteps = m_physicsStepIndex - m_lastJumpPhysicsStep;
	float tilePhase = fmodf(m_cubeCurrentPosition.x, TILE_TO_GD_UNITS);

	m_cubeVelocity.y = m_isGravityReversed ? -PLAYER_DEFAULT_JUMP_FORCE : PLAYER_DEFAULT_JUMP_FORCE;
	m_owner->m_gameplayStatsOnLevel.m_jumpCount++;
	m_isGrounded = false;
	m_isRingInputBuffered = false;

	m_lastJumpPhysicsStep = m_physicsStepIndex;

	g_engine->m_console->AddLine(Stringf("JUMP step=%d x=%.3f phase=%.3f previousAirSteps=%d", m_physicsStepIndex, m_cubeCurrentPosition.x, tilePhase, airborneSteps), Rgba8::CYAN);

	return true;
}

//-----------------------------------------------------------------------------------------------
bool Player::TryConsumeBufferedRingInput()
{
	if (!m_isJumpInputDown)	return false;
	if (!m_isRingInputBuffered)	return false;

	m_isRingInputBuffered = false;
	return true;
}