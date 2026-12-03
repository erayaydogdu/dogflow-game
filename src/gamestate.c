#include "gamestate.h"

static GameState s_state = GAME_STATE_MENU;

GameState GetGameState(void)
{
	return s_state;
}

void SetGameState(GameState state)
{
	s_state = state;
}
