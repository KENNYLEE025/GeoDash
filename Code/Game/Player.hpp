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

	void Update(float deltaSeconds);
	void UpdateMovement_Input(float deltaSeconds);

	void RenderCube() const;


public:
	Vec2 m_cameraPosition;
	Vec2 m_cameraVelocity;
	float m_acceleration = 0.f;
	float m_defaultJumpForce = 0.f;
	
	Game* m_owner = nullptr;

	AABB2 m_physicsHitbox = AABB2(Vec2::ZERO, Vec2(30.f, 30.f));
	Vec2 m_cubePosition = Vec2(0.f, 15.f);
};