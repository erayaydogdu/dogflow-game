#ifndef GAMESTATE_H_
#define GAMESTATE_H_

/** Which screen the game is on. */
typedef enum GameState
{
	GAME_STATE_MENU,
	GAME_STATE_HELP,
	GAME_STATE_PLAYING,
	GAME_STATE_PAUSED,
	GAME_STATE_GAME_OVER
} GameState;

/** @return The current game state. */
GameState GetGameState(void);

/** @param state The new game state. */
void SetGameState(GameState state);

#endif
