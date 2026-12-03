#ifndef BONE_H_
#define BONE_H_

#include <stdbool.h>

#include "raylib.h"

/** A falling bone that grants extra lives when caught. */
typedef struct Bone
{
	int bonusLives;     /**< Lives granted when caught. */
	Vector2 position;   /**< Center position in screen pixels. */
	float fallSpeed;    /**< Pixels/second. */
	bool active;
} Bone;

/**
 * Loads the bone texture. Must be called after InitWindow().
 * @return false if the texture could not be loaded.
 */
bool BoneInit(void);

/** Releases the bone texture. Safe to call even if BoneInit() failed. */
void BoneShutdown(void);

/** Deactivates the bone. */
void ResetBone(Bone *bone);

/** Activates the bone at a random position above the screen. */
void SpawnBone(Bone *bone);

/**
 * Moves the bone and checks whether the bed caught it.
 * @param deltaTime Seconds since the last frame.
 * @return Number of lives gained this frame (0 if not caught).
 */
int UpdateBone(Bone *bone, float deltaTime);

/** Draws the bone if it is active. */
void DrawBone(const Bone *bone);

/**
 * Draws the bone texture as an icon (used for the lives display).
 * @param center Center of the icon in screen pixels.
 * @param width Icon width in pixels; height keeps the texture's aspect ratio.
 */
void DrawBoneIcon(Vector2 center, float width);

#endif
