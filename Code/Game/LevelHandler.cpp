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
	Player const* player = m_owner->m_player;
	if (!player)	return;

	float renderMinX = player->m_cubeCurrentPosition.x - 500.f;
	float renderMaxX = player->m_cubeCurrentPosition.x + 500.f;

	float renderMinY = player->m_cubeCurrentPosition.y - 500.f;
	float renderMaxY = player->m_cubeCurrentPosition.y + 500.f;

	for (GDObject const* object : m_levelProperties->m_gdObjects)
	{
		if (!object)	continue;

		float objectX = object->m_gdPosition.x;
		if (objectX < renderMinX)	continue;
		if (objectX > renderMaxX)	continue;

		float objectY = object->m_gdPosition.y;
		if (objectY < renderMinY)	continue;
		if (objectY > renderMaxY)	continue;

		std::vector<Vertex> verts;
		Texture* texture = nullptr;
		if (!object) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties)	continue;

		texture = spriteProperties->m_texture;
		AddVertsForTransformedTextureBox90(verts, *object, *spriteProperties);

		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		g_engine->m_renderer->BindTexture(texture);
		g_engine->m_renderer->DrawVertexArray((int)verts.size(), verts.data());
	}
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::RenderObjects_DebugHitboxes() const
{
	if (!m_levelProperties)	return;

	Player const* player = m_owner->m_player;
	if (!player)	return;

	float renderMinX = player->m_cubeCurrentPosition.x - 500.f;
	float renderMaxX = player->m_cubeCurrentPosition.x + 500.f;

	std::vector<Vertex> verts;
	verts.reserve(512);

	for (GDObject const* object : m_levelProperties->m_gdObjects)
	{
		if (!object)	continue;
		float objectX = object->m_gdPosition.x;

		if (objectX < renderMinX)	continue;
		if (objectX > renderMaxX)	continue;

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
	return GetTransformedWorldAABBFromLocalBox(object.m_gdPosition, spriteProperties.m_spriteLocalHitbox, object.m_rotation, object.m_flipX, object.m_flipY);
}

//-----------------------------------------------------------------------------------------------
AABB2 LevelHandler::GetWorldCosmeticBox(GDObject const& object, SpriteProperties const& spriteProperties) const
{
	return GetTransformedWorldAABBFromLocalBox(object.m_gdPosition, spriteProperties.m_textureCosmeticBox, object.m_rotation, object.m_flipX, object.m_flipY);
}

//-----------------------------------------------------------------------------------------------
void LevelHandler::CheckPlayerCollision(Player* player)
{
	if (!player) return;
	if (!m_levelProperties) return;
	if (!player->m_isAlive) return;

	float playerMinX = GetMin(player->m_cubePreviousPosition.x, player->m_cubeCurrentPosition.x);
	float playerMaxX = GetMax(player->m_cubePreviousPosition.x, player->m_cubeCurrentPosition.x);
	float playerMinY = GetMin(player->m_cubePreviousPosition.y, player->m_cubeCurrentPosition.y);
	float playerMaxY = GetMax(player->m_cubePreviousPosition.y, player->m_cubeCurrentPosition.y);

	float updatePadding = 50.f;

	float updateMinX = playerMinX - updatePadding;
	float updateMaxX = playerMaxX + updatePadding;
	float updateMinY = playerMinY - updatePadding;
	float updateMaxY = playerMaxY + updatePadding;

	AABB2 playerHitbox = GetPlayerRegularBoundsFromPosition(player->m_cubeCurrentPosition);

	// Select only one overlapping pad for this physics step.
	// This prevents two blue pads from toggling gravity twice and cancelling each other out.
	GDObject* padToActivate = nullptr;

	for (GDObject* object : m_levelProperties->m_gdObjects)
	{
		if (!object) continue;
		if (object->m_canNoLongerActivate) continue;

		float objectX = object->m_gdPosition.x;
		if (objectX < updateMinX || objectX > updateMaxX) continue;

		float objectY = object->m_gdPosition.y;
		if (objectY < updateMinY || objectY > updateMaxY) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties) continue;
		if (spriteProperties->m_metaData != PAD) continue;

		AABB2 objectHitbox = GetWorldHitbox(*object, *spriteProperties);
		if (!DoAABBsOverlap2D(playerHitbox, objectHitbox)) continue;

		if (!padToActivate)
		{
			padToActivate = object;
			continue;
		}

		bool isFartherLeft = object->m_gdPosition.x < padToActivate->m_gdPosition.x;
		bool hasSameX = object->m_gdPosition.x == padToActivate->m_gdPosition.x;
		bool isLower = object->m_gdPosition.y < padToActivate->m_gdPosition.y;
		bool hasSamePosition = hasSameX && object->m_gdPosition.y == padToActivate->m_gdPosition.y;
		bool hasLowerID = object->m_objectID < padToActivate->m_objectID;

		if (isFartherLeft || (hasSameX && isLower) || (hasSamePosition && hasLowerID))
		{
			padToActivate = object;
		}
	}

	bool didActivateJumpObjectThisStep = false;

	for (GDObject* object : m_levelProperties->m_gdObjects)
	{
		if (!object) continue;
		if (object->m_canNoLongerActivate) continue;

		float objectX = object->m_gdPosition.x;
		if (objectX < updateMinX) continue;
		if (objectX > updateMaxX) continue;

		float objectY = object->m_gdPosition.y;
		if (objectY < updateMinY || objectY > updateMaxY) continue;

		SpriteProperties const* spriteProperties = SpriteProperties::GetByID(object->m_objectID);
		if (!spriteProperties) continue;

		AABB2 objectHitbox = GetWorldHitbox(*object, *spriteProperties);

		if (!DoAABBsOverlap2D(playerHitbox, objectHitbox)) continue;

		if (spriteProperties->m_metaData == LEVEL_COMPLETE)
		{
			player->m_isLevelComplete = true;
			return;
		}
		if (spriteProperties->m_metaData == HAZARD)
		{
			if (!player->m_isInvincible)
			{
				player->m_isAlive = false;
			}
			return;
		}
		if (spriteProperties->m_metaData == SPEED)
		{
			player->OnEvent_SpeedPortalOverlap(object);
			continue;
		}
		if (spriteProperties->m_metaData == RING)
		{
			player->OnEvent_RingOverlap(object);
			didActivateJumpObjectThisStep = true;
			continue;
		}
		if (spriteProperties->m_metaData == PAD)
		{
			if (object != padToActivate) continue;

			player->OnEvent_PadOverlap(object);
			didActivateJumpObjectThisStep = true;
			continue;
		}
		if (spriteProperties->m_metaData == PLATFORM)
		{
			if (didActivateJumpObjectThisStep) continue;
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
void LevelHandler::AddVertsForTransformedTextureBox90(std::vector<Vertex>& verts, GDObject const& object, SpriteProperties const& spriteProperties) const
{
	AABB2 localBox = spriteProperties.m_textureCosmeticBox;

	// Get Local Hitboxes
	Vec2 localBottomLeft = Vec2(localBox.m_mins.x, localBox.m_mins.y);
	Vec2 localBottomRight = Vec2(localBox.m_maxs.x, localBox.m_mins.y);
	Vec2 localTopRight = Vec2(localBox.m_maxs.x, localBox.m_maxs.y);
	Vec2 localTopLeft = Vec2(localBox.m_mins.x, localBox.m_maxs.y);

	// Apply Flip Operation
	localBottomLeft = FlipLocalPointAroundCenter(localBottomLeft, object.m_flipX, object.m_flipY);
	localBottomRight = FlipLocalPointAroundCenter(localBottomRight, object.m_flipX, object.m_flipY);
	localTopRight = FlipLocalPointAroundCenter(localTopRight, object.m_flipX, object.m_flipY);
	localTopLeft = FlipLocalPointAroundCenter(localTopLeft, object.m_flipX, object.m_flipY);

	// Apply Rotation Operation
	localBottomLeft = RotateLocalPointAroundCenter90(localBottomLeft, object.m_rotation);
	localBottomRight = RotateLocalPointAroundCenter90(localBottomRight, object.m_rotation);
	localTopRight = RotateLocalPointAroundCenter90(localTopRight, object.m_rotation);
	localTopLeft = RotateLocalPointAroundCenter90(localTopLeft, object.m_rotation);

	// Convert Local Point to World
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
FloatRange LevelHandler::GetPlayerUpdateBoundsX(Player* player) const
{
	float xOffset = 50.f;
	return FloatRange(player->m_cubeCurrentPosition.x - xOffset, player->m_cubeCurrentPosition.x + xOffset);
}

//-----------------------------------------------------------------------------------------------
FloatRange LevelHandler::GetPlayerUpdateBoundsY(Player* player) const
{
	float yOffset = 50.f;
	return FloatRange(player->m_cubeCurrentPosition.y - yOffset, player->m_cubeCurrentPosition.y + yOffset);
}

//-----------------------------------------------------------------------------------------------
FloatRange LevelHandler::GetPlayerRenderBoundsX(Player* player) const
{
	float xOffset = 500.f;
	return FloatRange(player->m_cubeCurrentPosition.x - xOffset, player->m_cubeCurrentPosition.x + xOffset);
}

//-----------------------------------------------------------------------------------------------
FloatRange LevelHandler::GetPlayerRenderBoundsY(Player* player) const
{
	float yOffset = 500.f;
	return FloatRange(player->m_cubeCurrentPosition.x - yOffset, player->m_cubeCurrentPosition.x + yOffset);
}