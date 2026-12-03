#ifndef BED_H_
#define BED_H_

#include <stdbool.h>

#include "raylib.h"

/**
 * Loads the bed texture. Must be called after InitWindow().
 * @return false if the texture could not be loaded.
 */
bool BedInit(void);

/** Releases the bed texture. Safe to call even if BedInit() failed. */
void BedShutdown(void);

/** Puts the bed back in the middle of the screen. */
void ResetBed(void);

/**
 * Moves the bed: follows the mouse when it moves, or Left/Right/A/D keys.
 * The bed always stays fully on screen.
 * @param deltaTime Seconds since the last frame.
 */
void UpdateBed(float deltaTime);

/** @return Center of the bed in screen pixels. */
Vector2 GetBedPosition(void);

/**
 * @param position Center of a falling object in screen pixels.
 * @return true if the object is inside the bed's catch area.
 */
bool IsCaughtByBed(Vector2 position);

/** Draws the bed at its current position. */
void DrawBed(void);

#endif
