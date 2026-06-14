#pragma once

#include "Game/Game.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"

class Game;

//-----------------------------------------------------------------------------------------------
class Player
{
public:
	Player() = default;
	Player(Game* owner);
	~Player();

	void InitializePlayerCamera();
	void ShutdownPlayerCamera();

	void Update(float deltaSeconds);
	void UpdateMovement_Input(float deltaSeconds);
	void UpdateMovement_Camera();
	void UpdateMovement_Physics(float deltaSeconds);

	void Update_OnEventCrashed(float deltaSeconds);

	void Render() const;
	void RenderCube() const;


public:
	Game* m_owner = nullptr;
	Camera* m_playerViewCamera		= nullptr;

	Vec2 m_cameraPosition;
	Vec2 m_cameraVelocity;

	AABB2 m_physicsHitbox			= AABB2(Vec2::ZERO, Vec2(30.f, 30.f));
	Vec2 m_cubePosition				= Vec2(0.f, 15.f);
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
};