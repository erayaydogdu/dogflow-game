#ifndef HIGHSCORE_H_
#define HIGHSCORE_H_

#include <stdbool.h>

/** Loads the high score from HIGHSCORE_PATH. A missing or invalid file means a high score of 0. */
void LoadHighScore(void);

/** @return The best score so far. */
int GetHighScore(void);

/**
 * Records a finished game's score, saving it to HIGHSCORE_PATH if it is a new record.
 * @return true if @p score is a new high score.
 */
bool SubmitScore(int score);

#endif
