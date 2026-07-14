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
	
	void ResetObjectStates();

	void Update(float deltaSeconds);

	void Render() const;

	void RenderObjects() const;
	void RenderObjects_DebugHitboxes() const;

	AABB2 GetObjectTextureCoords(Vec2 const& worldCenter, SpriteProperties const* spriteDefinition) const;
	AABB2 GetWorldHitbox(GDObject const& object, SpriteProperties const& spriteProperties) const;
	AABB2 GetWorldCosmeticBox(GDObject const& object, SpriteProperties const& spriteProperties) const;
	
	void CheckPlayerCollision(Player* player);

	Vec2 ConvertLocalPointToWorld(Vec2 const& worldCenter, Vec2 const& localPoint) const;
	void AddVertsForTransformedTextureBox90(std::vector<Vertex>& verts, GDObject const& object, SpriteProperties const& spriteProperties) const;

	FloatRange GetPlayerUpdateBoundsX(Player* player) const;
	FloatRange GetPlayerUpdateBoundsY(Player* player) const;
	FloatRange GetPlayerRenderBoundsX(Player* player) const;
	FloatRange GetPlayerRenderBoundsY(Player* player) const;

public:
	Game* m_owner = nullptr;
	LevelProperties* m_levelProperties = nullptr;

	int m_levelID = -1;
	std::vector<GDObject> m_objects;
};