#include "Game/LevelHandler.hpp"

#include "Game/GameUtils.hpp"
#include "Game/SpriteProperties.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/FloatRange.hpp"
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
	if (m_owner->m_player->m_canToggleHitboxes)	RenderObjects_DebugHitboxes();
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::RenderObjects() const
{
	if (!m_levelProperties)	return;

	FloatRange floatRange = GetPlayerUpdateBounds(m_owner->m_player);

	for (GDObject const* object : m_levelProperties->m_gdObjects)
	{
		if (!floatRange.IsOnRange(object->m_gdPosition.x)) continue;

		std::vector<Vertex> verts;
		Texture* texture = nullptr;
		if (!object) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties)	continue;

		texture = spriteProperties->m_texture;
		AddVertsForRotatedTextureBox90(verts, *object, *spriteProperties);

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
	return GetRotatedWorldAABBFromLocalBox(object.m_gdPosition, spriteProperties.m_spriteLocalHitbox, object.m_rotation);
}

//-----------------------------------------------------------------------------------------------
AABB2 LevelHandler::GetWorldCosmeticBox(GDObject const& object, SpriteProperties const& spriteProperties) const
{
	return GetRotatedWorldAABBFromLocalBox(object.m_gdPosition, spriteProperties.m_textureCosmeticBox, object.m_rotation);

}

//-----------------------------------------------------------------------------------------------
void LevelHandler::CheckPlayerCollision(Player* player)
{
	if (!player) return;
	if (!m_levelProperties) return;
	if (!player->m_isAlive) return;

	
	FloatRange floatRange = GetPlayerUpdateBounds(player);
	

	AABB2 playerHitbox = GetPlayerRegularBoundsFromPosition(player->m_cubeCurrentPosition);
	bool didActivateJumpObjectThisFrame = false;

	for (GDObject* object : m_levelProperties->m_gdObjects)
	{
		if (!object) continue;
		if (object->m_canNoLongerActivate) continue;
		if (!floatRange.IsOnRange(object->m_gdPosition.x)) continue;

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

//-----------------------------------------------------------------------------------------------
Vec2 LevelHandler::ConvertLocalPointToWorld(Vec2 const& worldCenter, Vec2 const& localPoint) const
{
	return worldCenter + Vec2((localPoint.x - 0.5f) * GD_UNITS_PER_TILE, (localPoint.y - 0.5f) * GD_UNITS_PER_TILE);
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::AddVertsForRotatedTextureBox90(std::vector<Vertex>& verts, GDObject const& object, SpriteProperties const& spriteProperties) const
{
	AABB2 localBox = spriteProperties.m_textureCosmeticBox;

	Vec2 localBottomLeft = Vec2(localBox.m_mins.x, localBox.m_mins.y);
	Vec2 localBottomRight = Vec2(localBox.m_maxs.x, localBox.m_mins.y);
	Vec2 localTopRight = Vec2(localBox.m_maxs.x, localBox.m_maxs.y);
	Vec2 localTopLeft = Vec2(localBox.m_mins.x, localBox.m_maxs.y);

	localBottomLeft = RotateLocalPointAroundCenter90(localBottomLeft, object.m_rotation);
	localBottomRight = RotateLocalPointAroundCenter90(localBottomRight, object.m_rotation);
	localTopRight = RotateLocalPointAroundCenter90(localTopRight, object.m_rotation);
	localTopLeft = RotateLocalPointAroundCenter90(localTopLeft, object.m_rotation);

	Vec2 worldBottomLeft = ConvertLocalPointToWorld(object.m_gdPosition, localBottomLeft);
	Vec2 worldBottomRight = ConvertLocalPointToWorld(object.m_gdPosition, localBottomRight);
	Vec2 worldTopRight = ConvertLocalPointToWorld(object.m_gdPosition, localTopRight);
	Vec2 worldTopLeft = ConvertLocalPointToWorld(object.m_gdPosition, localTopLeft);

	// Triangle 1
	verts.push_back(Vertex(Vec3(worldBottomLeft.x, worldBottomLeft.y, 0.f), Rgba8::WHITE, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(Vec3(worldBottomRight.x, worldBottomRight.y, 0.f), Rgba8::WHITE, Vec2(1.f, 0.f)));
	verts.push_back(Vertex(Vec3(worldTopRight.x, worldTopRight.y, 0.f), Rgba8::WHITE, Vec2(1.f, 1.f)));

	// Triangle 2
	verts.push_back(Vertex(Vec3(worldBottomLeft.x, worldBottomLeft.y, 0.f), Rgba8::WHITE, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(Vec3(worldTopRight.x, worldTopRight.y, 0.f), Rgba8::WHITE, Vec2(1.f, 1.f)));
	verts.push_back(Vertex(Vec3(worldTopLeft.x, worldTopLeft.y, 0.f), Rgba8::WHITE, Vec2(0.f, 1.f)));
}

//-----------------------------------------------------------------------------------------------
FloatRange LevelHandler::GetPlayerUpdateBounds(Player* player) const
{
	float xOffset = 500.f;
	return FloatRange(player->m_cubeCurrentPosition.x - xOffset, player->m_cubeCurrentPosition.x + xOffset);
}