#ifndef GAME_H_
#define GAME_H_

#include <stdbool.h>

/** Sets up the game and shows the main menu. Call after all module Init functions succeeded. */
void GameInit(void);

/**
 * Runs one frame of input and game logic for the current screen.
 * @param deltaTime Seconds since the last frame.
 */
void GameUpdate(float deltaTime);

/** Draws the current screen. Must be called between BeginDrawing() and EndDrawing(). */
void GameDraw(void);

/** @return true once the player picked "Quit" in the main menu. */
bool GameShouldQuit(void);

#endif
