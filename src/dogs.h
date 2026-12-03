#ifndef DOGS_H_
#define DOGS_H_

#include <stdbool.h>

#include "raylib.h"

/** A falling dog. Dogs live in a fixed-size pool owned by the caller. */
typedef struct Dog
{
	int spriteIndex;     /**< Index into the dog sprite sheet, 0..DOG_SPRITE_COUNT-1. */
	Vector2 position;    /**< Center position in screen pixels. */
	float runningSpeed;  /**< Pixels/second. */
	bool active;         /**< Whether this pool slot is in use. */
} Dog;

/** What happened to the dogs during one UpdateDogs() call. */
typedef struct DogsUpdateResult
{
	int caught;  /**< Dogs that landed in the bed. */
	int missed;  /**< Dogs that fell off the bottom of the screen. */
} DogsUpdateResult;

/**
 * Loads the dog sprite sheet. Must be called after InitWindow().
 * @return false if the texture could not be loaded.
 */
bool DogsInit(void);

/** Releases the dog sprite sheet. Safe to call even if DogsInit() failed. */
void DogsShutdown(void);

/**
 * Deactivates every dog in the pool.
 * @param dogs Pool of dogs.
 * @param count Number of elements in @p dogs.
 */
void ResetDogs(Dog *dogs, int count);

/**
 * Activates a dog in a free pool slot at a random position above the screen.
 * @param extraSpeed Pixels/second added to the random base speed (difficulty).
 * @return false if the pool is full.
 */
bool SpawnDog(Dog *dogs, int count, float extraSpeed);

/**
 * Moves every active dog and removes the ones that were caught or missed.
 * @param deltaTime Seconds since the last frame.
 */
DogsUpdateResult UpdateDogs(Dog *dogs, int count, float deltaTime);

/** Draws every active dog. */
void DrawDogs(const Dog *dogs, int count);

#endif
