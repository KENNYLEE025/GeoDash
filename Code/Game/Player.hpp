#pragma once

#include "Game/Game.hpp"
#include "Game/SpriteProperties.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Texture.hpp"

class Game;

//-----------------------------------------------------------------------------------------------
class Player
{
public:
	Player() = default;
	Player(Game* owner);
	~Player();

	void InitializePlayerTexture();
	void InitializePlayerCamera();
	void ShutdownPlayerCamera();
	void ResetPlayerPosition();

	void Update(float deltaSeconds);
	void UpdateMovement_Input(float deltaSeconds);
	void Update_PlayerVisuals();
	void UpdateMovement_Camera();
	void UpdateMovement_Physics(float deltaSeconds);
	void Update_LevelProgression();
	void Update_OnEventCrashed(float deltaSeconds);

	void OnEvent_CubePlatformCollision(AABB2 playerHitbox, AABB2 objectHitbox);
	void OnEvent_RingOverlap(GDObject* ring);
	void OnEvent_PadOverlap(GDObject* pad);

	void Render() const;
	void Render_CubeHitboxes() const;
	void RenderUI() const;

	void Render_CubeTexture() const;


	float CalculateNearestQuadrantDegrees(float degrees);

public:
	Game* m_owner = nullptr;
	Camera* m_playerViewCamera		= nullptr;
	Texture* m_texture = nullptr;

	Vec2 m_cameraPosition;
	Vec2 m_cameraVelocity;
	
	// Hitbox debugger
	AABB2 m_physicsHitbox			= AABB2(Vec2::ZERO, Vec2(30.f, 30.f));
	AABB2 m_platformCollisionHitbox = AABB2(11.f, 11.f, 19.f, 19.f);
	OBB2 m_orientedHitbox			= OBB2();
	
	Vec2 m_cubeCurrentPosition		= Vec2(0.f, 15.f);
	Vec2 m_cubePreviousPosition		= Vec2(0.f, 15.f);
	Vec2 m_cubeVelocity				= Vec2::ZERO;
	Vec2 m_angularVelocity			= Vec2::ZERO;
	float m_acceleration = 0.f;

	bool m_isAlive					= true;
	bool m_isLevelComplete			= false;
	bool m_isGrounded				= true;
	bool m_isJumpingAfterLanding	= false;
	bool m_isGravityReversed		= false;
	float m_defaultKillZoneY		= 300.f;
	
	float m_crashTimerElapsedSeconds = 0.f;
	float m_playerTimer = 0.f;

	float m_playerProgressPercentage = 0.f;

public:	// DEBUG
	bool m_canToggleTextures = true;
	bool m_canToggleHitboxes = false;

	bool m_canAutoScroll = false;

};