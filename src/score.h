#ifndef SCORE_H_
#define SCORE_H_

#include <stdbool.h>

/** @return The current score. */
int GetScore(void);

/** @return The remaining lives. */
int GetLives(void);

/** @param points Points to add to the score. */
void AddScore(int points);

/** @param lives Lives to add; the total is capped at MAX_LIVES. */
void AddLives(int lives);

/**
 * Removes lives.
 * @param lives Lives to remove.
 * @return true if the player still has lives left, false if the game is over.
 */
bool RemoveLives(int lives);

/** Resets the score to 0 and the lives to INITIAL_LIVES. */
void ResetScore(void);

#endif
