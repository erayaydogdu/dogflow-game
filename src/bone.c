#include "bone.h"

#include <assert.h>
#include <stddef.h>

#include "bed.h"
#include "defines.h"

/* Owned: loaded in BoneInit, released in BoneShutdown. */
static Texture2D s_boneTexture;

bool BoneInit(void)
{
	s_boneTexture = LoadTexture(BONE_TEXTURE_PATH);
	if (!IsTextureValid(s_boneTexture))
	{
		TraceLog(LOG_ERROR, "Failed to load bone texture: %s", BONE_TEXTURE_PATH);
		return false;
	}
	return true;
}

void BoneShutdown(void)
{
	if (IsTextureValid(s_boneTexture))
	{
		UnloadTexture(s_boneTexture);
	}
	s_boneTexture = (Texture2D){ 0 };
}

void ResetBone(Bone *bone)
{
	assert(bone != NULL);
	bone->active = false;
}

void SpawnBone(Bone *bone)
{
	assert(bone != NULL);
	float x = (float)GetRandomValue(BONE_DRAW_WIDTH / 2, SCREEN_WIDTH - BONE_DRAW_WIDTH / 2);

	bone->position = (Vector2){ x, -(float)BONE_DRAW_HEIGHT };
	bone->fallSpeed = (float)GetRandomValue(RUN_SPEED_MIN, RUN_SPEED_MAX);
	bone->bonusLives = BONE_BONUS_LIVES;
	bone->active = true;
}

int UpdateBone(Bone *bone, float deltaTime)
{
	assert(bone != NULL);
	if (!bone->active) return 0;

	if (IsCaughtByBed(bone->position))
	{
		ResetBone(bone);
		return bone->bonusLives;
	}

	if (bone->position.y > SCREEN_HEIGHT + BONE_DRAW_HEIGHT / 2.0f)
	{
		ResetBone(bone);
		return 0;
	}

	bone->position.y += bone->fallSpeed * deltaTime;
	return 0;
}

void DrawBone(const Bone *bone)
{
	assert(bone != NULL);
	if (!bone->active) return;

	Rectangle source = { 0.0f, 0.0f, (float)BONE_SOURCE_WIDTH, (float)BONE_SOURCE_HEIGHT };
	Rectangle dest = {
		bone->position.x - BONE_DRAW_WIDTH / 2.0f,
		bone->position.y - BONE_DRAW_HEIGHT / 2.0f,
		(float)BONE_DRAW_WIDTH,
		(float)BONE_DRAW_HEIGHT
	};
	DrawTexturePro(s_boneTexture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

void DrawBoneIcon(Vector2 center, float width)
{
	float height = width * (float)BONE_SOURCE_HEIGHT / (float)BONE_SOURCE_WIDTH;

	Rectangle source = { 0.0f, 0.0f, (float)BONE_SOURCE_WIDTH, (float)BONE_SOURCE_HEIGHT };
	Rectangle dest = { center.x - width / 2.0f, center.y - height / 2.0f, width, height };
	DrawTexturePro(s_boneTexture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}
