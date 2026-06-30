#include "Game/LevelHandler.hpp"

#include "Game/GameUtils.hpp"
#include "Game/SpriteProperties.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"

//-----------------------------------------------------------------------------------------------
LevelHandler::LevelHandler(Game* owner, int levelID, LevelProperties* levelProperties)
	: m_owner(owner)
	, m_levelProperties(levelProperties)
{
	m_levelID = levelID;
	GUARANTEE_OR_DIE(m_levelProperties, "LevelProperties was null")
	ResetObjectStates();
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::ResetObjectStates()
{
	for (GDObject* object : m_levelProperties->m_gdObjects)
	{
		if (!object)	continue;
		object->m_canNoLongerActivate = false;
	}
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::Render() const
{
	RenderObjects();
	if (m_owner->m_player->m_canToggleTextures)	RenderObjects_DebugHitboxes();
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::RenderObjects() const
{
	if (!m_levelProperties)	return;

	for (GDObject const* object : m_levelProperties->m_gdObjects)
	{
		std::vector<Vertex> verts;
		Texture* texture = nullptr;
		if (!object) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties)	continue;
		AABB2 cosmeticBox = GetWorldCosmeticBox(*object, *spriteProperties);
 		texture = spriteProperties->m_texture;

		AddVertsForAABB2D(verts, cosmeticBox, Rgba8::WHITE);
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->BindTexture(texture);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::RenderObjects_DebugHitboxes() const
{
	if (!m_levelProperties)	return;

	std::vector<Vertex> verts;

	for (GDObject const* object : m_levelProperties->m_gdObjects)
	{
		if (!object)	continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties)	continue;

		AABB2 hitbox = GetWorldHitbox(*object, *spriteProperties);
		AddVertsForAABB2D(verts, hitbox, spriteProperties->m_hitboxLocalColor);
	}

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
}

//-----------------------------------------------------------------------------------------------
AABB2 LevelHandler::GetObjectTextureCoords(Vec2 const& worldCenter, SpriteProperties const* spriteDefinition) const
{
	Vec2 textureMinLocalCoords = ConvertTileCoordsToGDCoords(spriteDefinition->m_textureCosmeticBox.m_mins * 2.f);
	Vec2 textureMaxLocalCoords = ConvertTileCoordsToGDCoords(spriteDefinition->m_textureCosmeticBox.m_maxs * 2.f);
	AABB2 bounds = AABB2(worldCenter + textureMinLocalCoords - Vec2(15.f, 15.f), worldCenter + textureMaxLocalCoords - Vec2(15.f, 15.f));
	return bounds;
}

//-----------------------------------------------------------------------------------------------
AABB2 LevelHandler::GetWorldHitbox(GDObject const& object, SpriteProperties const& spriteProperties) const
{
	Vec2 worldCenter = object.m_gdPosition;

	Vec2 localMins = spriteProperties.m_spriteLocalHitbox.m_mins;
	Vec2 localMaxs = spriteProperties.m_spriteLocalHitbox.m_maxs;

	Vec2 worldMins = worldCenter + Vec2((localMins.x - 0.5f) * GD_UNITS_PER_TILE, (localMins.y - 0.5f) * GD_UNITS_PER_TILE);
	Vec2 worldMaxs = worldCenter + Vec2((localMaxs.x - 0.5f) * GD_UNITS_PER_TILE, (localMaxs.y - 0.5f) * GD_UNITS_PER_TILE);

	return AABB2(worldMins, worldMaxs);
}

//-----------------------------------------------------------------------------------------------
AABB2 LevelHandler::GetWorldCosmeticBox(GDObject const& object, SpriteProperties const& spriteProperties) const
{
	Vec2 worldCenter = object.m_gdPosition;

	Vec2 localMins = spriteProperties.m_textureCosmeticBox.m_mins;
	Vec2 localMaxs = spriteProperties.m_textureCosmeticBox.m_maxs;

	Vec2 worldMins = worldCenter + Vec2((localMins.x - 0.5f) * GD_UNITS_PER_TILE, (localMins.y - 0.5f) * GD_UNITS_PER_TILE);
	Vec2 worldMaxs = worldCenter + Vec2((localMaxs.x - 0.5f) * GD_UNITS_PER_TILE, (localMaxs.y - 0.5f) * GD_UNITS_PER_TILE);

	return AABB2(worldMins, worldMaxs);
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::CheckPlayerCollision(Player* player)
{
	if (!player) return;
	if (!m_levelProperties) return;
	if (!player->m_isAlive) return;

	AABB2 playerHitbox = GetPlayerRegularBoundsFromPosition(player->m_cubeCurrentPosition);
	bool didActivateJumpObjectThisFrame = false;

	for (GDObject* object : m_levelProperties->m_gdObjects)
	{
		if (!object) continue;
		if (object->m_canNoLongerActivate) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties) continue;

		AABB2 objectHitbox = GetWorldHitbox(*object, *spriteProperties);
		AABB2 playerplatformHitbox = GetPlayerPlatformBoundsFromPosition(player->m_cubeCurrentPosition);

		if (!DoAABBsOverlap2D(playerHitbox, objectHitbox))
		{
			continue;
		}

		if (spriteProperties->m_metaData == LEVEL_COMPLETE)
		{
			player->m_isLevelComplete = true;
			return;
		}

		if (spriteProperties->m_metaData == HAZARD)
		{
			player->m_isAlive = false;
			return;
		}

		if (spriteProperties->m_metaData == RING)
		{
			if (DoAABBsOverlap2D(playerHitbox, objectHitbox))
			{
				player->OnEvent_RingOverlap(object);
				didActivateJumpObjectThisFrame = true;
				continue;
			}
		}

		if (spriteProperties->m_metaData == PAD)
		{
			if (DoAABBsOverlap2D(playerHitbox, objectHitbox))
			{
				player->OnEvent_PadOverlap(object);
				didActivateJumpObjectThisFrame = true;
				continue;
			}
		}

		if (spriteProperties->m_metaData == PLATFORM)
		{
			if (didActivateJumpObjectThisFrame)
			{
				continue;
			}
			

			player->OnEvent_CubePlatformCollision(playerHitbox, objectHitbox);
			continue;
		}
	}
}