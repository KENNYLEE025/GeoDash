#pragma once

#include "Game/PlayerProperties.hpp"
#include "Engine/Math/Vec2.hpp"

class Player
{
public:
	Player();
	~Player();

public:
	Vec2 m_position;
	Vec2 m_velocity;
	float m_acceleration = 0.f;
	float m_defaultJumpForce = 0.f;
};