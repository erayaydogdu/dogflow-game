#include "score.h"

#include "defines.h"

static int s_score = 0;
static int s_lives = INITIAL_LIVES;

int GetScore(void)
{
	return s_score;
}

int GetLives(void)
{
	return s_lives;
}

void AddScore(int points)
{
	s_score += points;
}

void AddLives(int lives)
{
	s_lives += lives;
	if (s_lives > MAX_LIVES)
	{
		s_lives = MAX_LIVES;
	}
}

bool RemoveLives(int lives)
{
	s_lives -= lives;
	return s_lives > 0;
}

void ResetScore(void)
{
	s_lives = INITIAL_LIVES;
	s_score = 0;
}
