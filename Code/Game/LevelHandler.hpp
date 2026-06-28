#pragma once

#include "Game/GDObject.hpp"
#include "Game/LevelProperties.hpp"
#include "Game/Player.hpp"

#include <vector>

class Game;
class Player;
class SpriteProperties;

//-----------------------------------------------------------------------------------------------
class LevelHandler
{
public:
	LevelHandler() = default;
	LevelHandler(Game* owner, int levelID, LevelProperties* levelProperties);
	~LevelHandler() = default;

	void Update(float deltaSeconds);
	void Render() const;

	void RenderObjects() const;
	void RenderObjects_DebugHitboxes() const;

	AABB2 GetTileWorldBounds(Vec2 const& gdPosition) const;
	AABB2 GetWorldHitbox(GDObject const& object, SpriteProperties const& spriteProperties) const;
	
	void CheckPlayerCollision(Player* player);

public:
	Game* m_owner = nullptr;
	LevelProperties* m_levelProperties = nullptr;

	int m_levelID = -1;
	std::vector<GDObject> m_objects;
};