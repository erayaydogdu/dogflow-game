#ifndef POPUP_H_
#define POPUP_H_

#include "raylib.h"

/** Removes all popups. */
void ResetPopups(void);

/**
 * Shows a short text that floats up and fades out. If all slots are busy, the oldest popup is replaced.
 * @param text Text to show; copied (and truncated if too long), so a TextFormat() result is fine.
 * @param position Center of the text in screen pixels.
 */
void SpawnPopup(const char *text, Vector2 position, Color color);

/** @param deltaTime Seconds since the last frame. */
void UpdatePopups(float deltaTime);

/** Draws all active popups. */
void DrawPopups(void);

#endif
