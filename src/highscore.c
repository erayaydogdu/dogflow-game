#include "highscore.h"

#include <stdio.h>

#include "raylib.h"

#include "defines.h"

static int s_highScore = 0;

void LoadHighScore(void)
{
	s_highScore = 0;

	FILE *file = fopen(HIGHSCORE_PATH, "r");
	if (file == NULL) return;  // first run: no file yet

	int value = 0;
	if (fscanf(file, "%d", &value) == 1 && value >= 0)
	{
		s_highScore = value;
	}
	else
	{
		TraceLog(LOG_WARNING, "Ignoring invalid high score file: %s", HIGHSCORE_PATH);
	}
	fclose(file);
}

int GetHighScore(void)
{
	return s_highScore;
}

static bool SaveHighScore(void)
{
	FILE *file = fopen(HIGHSCORE_PATH, "w");
	if (file == NULL)
	{
		TraceLog(LOG_WARNING, "Could not save high score to %s", HIGHSCORE_PATH);
		return false;
	}

	bool ok = fprintf(file, "%d\n", s_highScore) > 0;
	if (fclose(file) != 0) ok = false;
	return ok;
}

bool SubmitScore(int score)
{
	if (score <= s_highScore) return false;

	s_highScore = score;
	SaveHighScore();  // a failed save is logged; the record still counts for this session
	return true;
}
