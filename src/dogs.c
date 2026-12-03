#include "dogs.h"

#include <assert.h>
#include <stddef.h>

#include "bed.h"
#include "defines.h"

/* Owned: loaded in DogsInit, released in DogsShutdown. */
static Texture2D s_dogSprite;

bool DogsInit(void)
{
	s_dogSprite = LoadTexture(DOG_SPRITE_PATH);
	if (!IsTextureValid(s_dogSprite))
	{
		TraceLog(LOG_ERROR, "Failed to load dog sprite: %s", DOG_SPRITE_PATH);
		return false;
	}
	return true;
}

void DogsShutdown(void)
{
	if (IsTextureValid(s_dogSprite))
	{
		UnloadTexture(s_dogSprite);
	}
	s_dogSprite = (Texture2D){ 0 };
}

static void UnsetDogAt(Dog *dogs, int count, int index)
{
	(void)count; /* only read by assert(), which NDEBUG removes */
	assert(dogs != NULL);
	assert(index >= 0 && index < count);
	dogs[index].active = false;
}

static void SetDogAt(Dog *dogs, int count, int index, Vector2 position, float runningSpeed)
{
	(void)count; /* only read by assert(), which NDEBUG removes */
	assert(dogs != NULL);
	assert(index >= 0 && index < count);
	dogs[index].position = position;
	dogs[index].runningSpeed = runningSpeed;
	dogs[index].spriteIndex = GetRandomValue(0, DOG_SPRITE_COUNT - 1);
	dogs[index].active = true;
}

static bool FindFreeDogIndex(const Dog *dogs, int count, int *outIndex)
{
	assert(dogs != NULL);
	assert(outIndex != NULL);
	for (int i = 0; i < count; i++)
	{
		if (!dogs[i].active)
		{
			*outIndex = i;
			return true;
		}
	}
	return false;
}

void ResetDogs(Dog *dogs, int count)
{
	for (int i = 0; i < count; i++)
	{
		UnsetDogAt(dogs, count, i);
	}
}

bool SpawnDog(Dog *dogs, int count, float extraSpeed)
{
	int index;
	if (!FindFreeDogIndex(dogs, count, &index)) return false;

	float runningSpeed = (float)GetRandomValue(RUN_SPEED_MIN, RUN_SPEED_MAX) + extraSpeed;
	float x = (float)GetRandomValue(DOG_DRAW_WIDTH / 2, SCREEN_WIDTH - DOG_DRAW_WIDTH / 2);

	SetDogAt(dogs, count, index, (Vector2){ x, -(float)DOG_DRAW_HEIGHT }, runningSpeed);
	return true;
}

DogsUpdateResult UpdateDogs(Dog *dogs, int count, float deltaTime)
{
	assert(dogs != NULL);
	DogsUpdateResult result = { 0 };

	for (int i = 0; i < count; i++)
	{
		if (!dogs[i].active) continue;

		if (dogs[i].position.y > SCREEN_HEIGHT + DOG_DRAW_HEIGHT / 2.0f)
		{
			UnsetDogAt(dogs, count, i);
			result.missed++;
			continue;
		}

		if (IsCaughtByBed(dogs[i].position))
		{
			UnsetDogAt(dogs, count, i);
			result.caught++;
			continue;
		}

		dogs[i].position.y += dogs[i].runningSpeed * deltaTime;
	}

	return result;
}

static void DrawDog(const Dog *dog)
{
	int column = dog->spriteIndex % DOG_SPRITE_COLUMNS;
	int row = dog->spriteIndex / DOG_SPRITE_COLUMNS;

	Rectangle source = {
		(float)(column * DOG_SPRITE_ITEM_WIDTH),
		(float)(row * DOG_SPRITE_ITEM_HEIGHT),
		(float)DOG_SPRITE_ITEM_WIDTH,
		(float)DOG_SPRITE_ITEM_HEIGHT
	};
	Rectangle dest = {
		dog->position.x - DOG_DRAW_WIDTH / 2.0f,
		dog->position.y - DOG_DRAW_HEIGHT / 2.0f,
		(float)DOG_DRAW_WIDTH,
		(float)DOG_DRAW_HEIGHT
	};
	DrawTexturePro(s_dogSprite, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

void DrawDogs(const Dog *dogs, int count)
{
	assert(dogs != NULL);
	for (int i = 0; i < count; i++)
	{
		if (dogs[i].active)
		{
			DrawDog(&dogs[i]);
		}
	}
}
