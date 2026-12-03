#include "bed.h"

#include <math.h>

#include "defines.h"

/* Owned: loaded in BedInit, released in BedShutdown. */
static Texture2D s_bedTexture;
static float s_bedX = SCREEN_WIDTH / 2.0f;

bool BedInit(void)
{
	s_bedTexture = LoadTexture(BED_TEXTURE_PATH);
	if (!IsTextureValid(s_bedTexture))
	{
		TraceLog(LOG_ERROR, "Failed to load bed texture: %s", BED_TEXTURE_PATH);
		return false;
	}
	return true;
}

void BedShutdown(void)
{
	if (IsTextureValid(s_bedTexture))
	{
		UnloadTexture(s_bedTexture);
	}
	s_bedTexture = (Texture2D){ 0 };
}

void ResetBed(void)
{
	s_bedX = SCREEN_WIDTH / 2.0f;
}

void UpdateBed(float deltaTime)
{
	Vector2 mouseDelta = GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
	{
		s_bedX = GetMousePosition().x;
	}

	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
	{
		s_bedX -= BED_KEYBOARD_SPEED * deltaTime;
	}
	if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
	{
		s_bedX += BED_KEYBOARD_SPEED * deltaTime;
	}

	const float minX = BED_SOURCE_WIDTH / 2.0f;
	const float maxX = SCREEN_WIDTH - BED_SOURCE_WIDTH / 2.0f;
	s_bedX = fminf(fmaxf(s_bedX, minX), maxX);
}

Vector2 GetBedPosition(void)
{
	return (Vector2){ s_bedX, SCREEN_HEIGHT - BED_SOURCE_HEIGHT / 2.0f };
}

bool IsCaughtByBed(Vector2 position)
{
	Vector2 bedPosition = GetBedPosition();
	return fabsf(position.x - bedPosition.x) < BED_SOURCE_WIDTH / 2.0f &&
	       fabsf(position.y - bedPosition.y) < BED_SOURCE_HEIGHT / 3.0f;
}

void DrawBed(void)
{
	Vector2 position = GetBedPosition();
	position.x -= BED_SOURCE_WIDTH / 2.0f;
	position.y -= BED_SOURCE_HEIGHT / 2.0f;

	Rectangle source = { 0.0f, 0.0f, (float)BED_SOURCE_WIDTH, (float)BED_SOURCE_HEIGHT };
	DrawTextureRec(s_bedTexture, source, position, WHITE);
}
