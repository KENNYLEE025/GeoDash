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
	void UpdateMovement(float deltaSeconds);

public:
	Vec2 m_position;
	Vec2 m_velocity;
	float m_acceleration = 0.f;
	float m_defaultJumpForce = 0.f;
	
	Game* m_owner = nullptr;
};