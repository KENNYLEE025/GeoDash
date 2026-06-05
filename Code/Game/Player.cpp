#include "Game/Player.hpp"

#include "Engine/Core/Engine.hpp"
#include "Game/PlayerProperties.hpp"

//-----------------------------------------------------------------------------------------------
Player::Player(Game* owner)
	: m_owner(owner)
{
}

//-----------------------------------------------------------------------------------------------
Player::~Player()
{
}

//-----------------------------------------------------------------------------------------------
void Player::UpdateMovement(float deltaSeconds)
{
	if (g_engine->m_input->isKeyDown('A'))
	{
		m_position.x -= CUBE_DEFAULT_SPEED * deltaSeconds;
	}
	if (g_engine->m_input->isKeyDown('D'))
	{
		m_position.x += CUBE_DEFAULT_SPEED * deltaSeconds;
	}
}