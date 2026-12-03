#include "game.h"

#include <math.h>

#include "raylib.h"

#include "bed.h"
#include "bone.h"
#include "defines.h"
#include "dogs.h"
#include "gamestate.h"
#include "highscore.h"
#include "menu.h"
#include "popup.h"
#include "score.h"

/* ---------------------------------------------------------------- menus */

static const char *const MAIN_MENU_ITEMS[] = { "Play", "How to Play", "Quit" };
enum { MAIN_MENU_PLAY, MAIN_MENU_HELP, MAIN_MENU_QUIT };

static const char *const HELP_MENU_ITEMS[] = { "Back" };

static const char *const PAUSE_MENU_ITEMS[] = { "Resume", "Restart", "Main Menu" };
enum { PAUSE_MENU_RESUME, PAUSE_MENU_RESTART, PAUSE_MENU_MAIN_MENU };

static const char *const GAME_OVER_MENU_ITEMS[] = { "Play Again", "Main Menu" };
enum { GAME_OVER_MENU_PLAY_AGAIN, GAME_OVER_MENU_MAIN_MENU };

/* ---------------------------------------------------------------- look */

static const Color SKY_TOP_COLOR = { 135, 206, 235, 255 };
static const Color SKY_BOTTOM_COLOR = { 235, 248, 255, 255 };
static const Color GROUND_COLOR = { 112, 176, 84, 255 };
static const Color TITLE_COLOR = { 230, 126, 34, 255 };
static const Color PANEL_COLOR = { 250, 250, 250, 240 };

#define GROUND_HEIGHT 24
#define PANEL_WIDTH 680

/* ---------------------------------------------------------------- state */

/** Everything that belongs to the running game. */
typedef struct Game
{
	Dog dogs[DOG_MAX_COUNT];
	Bone bone;
	float playTime;        /**< Seconds spent playing (pauses excluded). */
	float nextDogTimer;    /**< Seconds until the next dog spawns. */
	int nextBoneScore;     /**< Score at which the next bone spawns. */
	int level;             /**< Difficulty level, starts at 1. */
	float missFlashTimer;  /**< Seconds left of the red "missed a dog" flash. */
	bool newHighScore;     /**< The finished game set a new record. */
	bool quitRequested;

	Menu mainMenu;
	Menu helpMenu;
	Menu pauseMenu;
	Menu gameOverMenu;
} Game;

static Game s_game;

/* ---------------------------------------------------------------- helpers */

static Menu MakeMenu(const char *const *items, int itemCount, int top)
{
	return (Menu){ .items = items, .itemCount = itemCount, .selected = 0, .top = top };
}

static void ChangeState(GameState state)
{
	SetGameState(state);
	if (state == GAME_STATE_PLAYING)
	{
		HideCursor();
	}
	else
	{
		ShowCursor();
	}
}

static int LevelForScore(int score)
{
	return 1 + score / LEVEL_SCORE_STEP;
}

static float SpawnIntervalForLevel(int level)
{
	return fmaxf(TIME_BETWEEN_DOGS_MIN, TIME_BETWEEN_DOGS - (float)(level - 1) * TIME_BETWEEN_DOGS_STEP);
}

static float ExtraSpeedForLevel(int level)
{
	return fminf((float)(level - 1) * DOG_SPEED_STEP, DOG_SPEED_BONUS_MAX);
}

static Vector2 AboveBed(void)
{
	Vector2 position = GetBedPosition();
	position.y -= BED_SOURCE_HEIGHT * 0.6f;
	return position;
}

static Rectangle CenteredPanel(float height)
{
	return (Rectangle){ (SCREEN_WIDTH - PANEL_WIDTH) / 2.0f, (SCREEN_HEIGHT - height) / 2.0f, (float)PANEL_WIDTH, height };
}

static void DrawTextCentered(const char *text, int y, int fontSize, Color color)
{
	DrawText(text, SCREEN_WIDTH / 2 - MeasureText(text, fontSize) / 2, y, fontSize, color);
}

static void DrawPanel(Rectangle panel)
{
	DrawRectangleRounded(panel, 0.08f, 8, PANEL_COLOR);
	DrawRectangleRoundedLinesEx(panel, 0.08f, 8, 2.0f, LIGHTGRAY);
}

/* ---------------------------------------------------------------- game flow */

static void StartNewGame(Game *game)
{
	game->playTime = 0.0f;
	game->nextDogTimer = GET_READY_TIME;
	game->nextBoneScore = BONE_SCORE_INTERVAL;
	game->level = 1;
	game->missFlashTimer = 0.0f;
	game->newHighScore = false;

	ResetScore();
	ResetBed();
	ResetBone(&game->bone);
	ResetDogs(game->dogs, ARRAY_COUNT(game->dogs));
	ResetPopups();

	ChangeState(GAME_STATE_PLAYING);
}

static void EndGame(Game *game)
{
	game->newHighScore = SubmitScore(GetScore());
	game->gameOverMenu.selected = 0;
	ChangeState(GAME_STATE_GAME_OVER);
}

static void GoToMainMenu(Game *game)
{
	game->mainMenu.selected = 0;
	ChangeState(GAME_STATE_MENU);
}

void GameInit(void)
{
	LoadHighScore();

	s_game.mainMenu = MakeMenu(MAIN_MENU_ITEMS, ARRAY_COUNT(MAIN_MENU_ITEMS), 400);
	s_game.helpMenu = MakeMenu(HELP_MENU_ITEMS, ARRAY_COUNT(HELP_MENU_ITEMS), 550);
	s_game.pauseMenu = MakeMenu(PAUSE_MENU_ITEMS, ARRAY_COUNT(PAUSE_MENU_ITEMS), 340);
	s_game.gameOverMenu = MakeMenu(GAME_OVER_MENU_ITEMS, ARRAY_COUNT(GAME_OVER_MENU_ITEMS), 440);
	s_game.quitRequested = false;

	ResetBed();
	ResetBone(&s_game.bone);
	ResetDogs(s_game.dogs, ARRAY_COUNT(s_game.dogs));
	GoToMainMenu(&s_game);
}

bool GameShouldQuit(void)
{
	return s_game.quitRequested;
}

/* ---------------------------------------------------------------- update */

static void HandleBone(Game *game, float deltaTime)
{
	int livesGained = UpdateBone(&game->bone, deltaTime);
	if (livesGained <= 0) return;

	int livesBefore = GetLives();
	AddLives(livesGained);
	if (GetLives() > livesBefore)
	{
		SpawnPopup(TextFormat("+%d LIFE", GetLives() - livesBefore), AboveBed(), DARKGREEN);
	}
	else
	{
		AddScore(BONE_BONUS_POINTS);
		SpawnPopup(TextFormat("+%d", BONE_BONUS_POINTS), AboveBed(), DARKGREEN);
	}
}

/** @return false if the game ended this frame. */
static bool HandleDogs(Game *game, float deltaTime)
{
	DogsUpdateResult result = UpdateDogs(game->dogs, ARRAY_COUNT(game->dogs), deltaTime);

	if (result.caught > 0)
	{
		AddScore(result.caught * POINTS_PER_DOG);
		SpawnPopup(TextFormat("+%d", result.caught * POINTS_PER_DOG), AboveBed(), TITLE_COLOR);
	}

	if (result.missed > 0)
	{
		game->missFlashTimer = MISS_FLASH_DURATION;
		if (!RemoveLives(result.missed))
		{
			EndGame(game);
			return false;
		}
	}

	game->nextDogTimer -= deltaTime;
	if (game->nextDogTimer <= 0.0f)
	{
		game->nextDogTimer += SpawnIntervalForLevel(game->level);
		SpawnDog(game->dogs, ARRAY_COUNT(game->dogs), ExtraSpeedForLevel(game->level));  // pool full: skip this spawn
	}
	return true;
}

static void HandleProgression(Game *game)
{
	int level = LevelForScore(GetScore());
	if (level > game->level)
	{
		game->level = level;
		SpawnPopup(TextFormat("LEVEL %d!", level), (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 3.0f }, TITLE_COLOR);
	}

	// every BONE_SCORE_INTERVAL points, spawn a bone (once per threshold)
	if (GetScore() >= game->nextBoneScore)
	{
		SpawnBone(&game->bone);
		game->nextBoneScore += BONE_SCORE_INTERVAL;
	}
}

static void UpdatePlaying(Game *game, float deltaTime)
{
	if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P) || !IsWindowFocused())
	{
		game->pauseMenu.selected = 0;
		ChangeState(GAME_STATE_PAUSED);
		return;
	}

	game->playTime += deltaTime;
	game->missFlashTimer = fmaxf(0.0f, game->missFlashTimer - deltaTime);

	UpdateBed(deltaTime);
	UpdatePopups(deltaTime);
	HandleBone(game, deltaTime);
	if (!HandleDogs(game, deltaTime)) return;
	HandleProgression(game);
}

static void UpdateMainMenuScreen(Game *game)
{
	switch (UpdateMenu(&game->mainMenu))
	{
		case MAIN_MENU_PLAY:
			StartNewGame(game);
			break;
		case MAIN_MENU_HELP:
			game->helpMenu.selected = 0;
			ChangeState(GAME_STATE_HELP);
			break;
		case MAIN_MENU_QUIT:
			game->quitRequested = true;
			break;
		default:
			break;  // MENU_NO_SELECTION
	}
}

static void UpdateHelpScreen(Game *game)
{
	if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) || UpdateMenu(&game->helpMenu) != MENU_NO_SELECTION)
	{
		ChangeState(GAME_STATE_MENU);
	}
}

static void UpdatePausedScreen(Game *game)
{
	if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
	{
		ChangeState(GAME_STATE_PLAYING);
		return;
	}

	switch (UpdateMenu(&game->pauseMenu))
	{
		case PAUSE_MENU_RESUME:
			ChangeState(GAME_STATE_PLAYING);
			break;
		case PAUSE_MENU_RESTART:
			StartNewGame(game);
			break;
		case PAUSE_MENU_MAIN_MENU:
			GoToMainMenu(game);
			break;
		default:
			break;  // MENU_NO_SELECTION
	}
}

static void UpdateGameOverScreen(Game *game)
{
	if (IsKeyPressed(KEY_R))
	{
		StartNewGame(game);
		return;
	}

	switch (UpdateMenu(&game->gameOverMenu))
	{
		case GAME_OVER_MENU_PLAY_AGAIN:
			StartNewGame(game);
			break;
		case GAME_OVER_MENU_MAIN_MENU:
			GoToMainMenu(game);
			break;
		default:
			break;  // MENU_NO_SELECTION
	}
}

void GameUpdate(float deltaTime)
{
	switch (GetGameState())
	{
		case GAME_STATE_MENU:
			UpdateMainMenuScreen(&s_game);
			break;
		case GAME_STATE_HELP:
			UpdateHelpScreen(&s_game);
			break;
		case GAME_STATE_PLAYING:
			UpdatePlaying(&s_game, deltaTime);
			break;
		case GAME_STATE_PAUSED:
			UpdatePausedScreen(&s_game);
			break;
		case GAME_STATE_GAME_OVER:
			UpdateGameOverScreen(&s_game);
			break;
	}
}

/* ---------------------------------------------------------------- draw */

static void DrawBackground(void)
{
	DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SKY_TOP_COLOR, SKY_BOTTOM_COLOR);
	DrawRectangle(0, SCREEN_HEIGHT - GROUND_HEIGHT, SCREEN_WIDTH, GROUND_HEIGHT, GROUND_COLOR);
}

static void DrawHud(const Game *game)
{
	DrawText(TextFormat("SCORE: %d", GetScore()), 16, 12, 32, BLACK);
	DrawText(TextFormat("BEST: %d", GetHighScore()), 16, 50, 20, DARKGRAY);

	const char *levelText = TextFormat("LEVEL %d", game->level);
	DrawText(levelText, SCREEN_WIDTH - 16 - MeasureText(levelText, 24), 12, 24, DARKGRAY);

	for (int i = 0; i < GetLives(); i++)
	{
		DrawBoneIcon((Vector2){ SCREEN_WIDTH - 40.0f - (float)i * 48.0f, 60.0f }, 44.0f);
	}

	if (game->playTime < GET_READY_TIME)
	{
		DrawTextCentered("Get Ready!", SCREEN_HEIGHT / 3, 56, TITLE_COLOR);
	}
}

static void DrawPlayfield(const Game *game)
{
	DrawBackground();
	DrawDogs(game->dogs, ARRAY_COUNT(game->dogs));
	DrawBone(&game->bone);
	DrawBed();
	DrawPopups();

	if (game->missFlashTimer > 0.0f)
	{
		float strength = game->missFlashTimer / MISS_FLASH_DURATION;
		DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(RED, 0.3f * strength));
	}

	DrawHud(game);
}

static void DrawMainMenuScreen(const Game *game)
{
	DrawBackground();
	DrawBed();

	DrawTextCentered("Dogflow", 140, 96, TITLE_COLOR);
	DrawTextCentered("Catch the falling dogs!", 250, 28, DARKGRAY);
	if (GetHighScore() > 0)
	{
		DrawTextCentered(TextFormat("BEST: %d", GetHighScore()), 310, 24, DARKGRAY);
	}

	DrawMenu(&game->mainMenu);
	DrawTextCentered("Mouse or arrow keys + Enter", SCREEN_HEIGHT - GROUND_HEIGHT - 140, 20, GRAY);
}

static void DrawHelpScreen(const Game *game)
{
	DrawBackground();
	Rectangle panel = CenteredPanel(520.0f);
	DrawPanel(panel);

	int y = (int)panel.y;
	DrawTextCentered("How to Play", y + 30, 44, TITLE_COLOR);
	// draw each line right after formatting it: TextFormat reuses a small set of static buffers
	DrawTextCentered("Move the bed with the mouse, or Left/Right (A/D).", y + 110, 20, DARKGRAY);
	DrawTextCentered(TextFormat("Catch a dog: +%d points.", POINTS_PER_DOG), y + 150, 20, DARKGRAY);
	DrawTextCentered("Miss a dog: lose a life. No lives left: game over.", y + 190, 20, DARKGRAY);
	DrawTextCentered(TextFormat("Every %d points a bone falls: catch it for +%d life (max %d).",
	                            BONE_SCORE_INTERVAL, BONE_BONUS_LIVES, MAX_LIVES), y + 230, 20, DARKGRAY);
	DrawTextCentered(TextFormat("Every %d points the level goes up: more, faster dogs.", LEVEL_SCORE_STEP),
	                 y + 270, 20, DARKGRAY);
	DrawTextCentered("Esc or P pauses the game.", y + 310, 20, DARKGRAY);
	DrawMenu(&game->helpMenu);
}

static void DrawPausedScreen(const Game *game)
{
	DrawPlayfield(game);
	DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.4f));

	Rectangle panel = CenteredPanel(300.0f);
	DrawPanel(panel);
	DrawTextCentered("Paused", (int)panel.y + 30, 48, TITLE_COLOR);
	DrawMenu(&game->pauseMenu);
}

static void DrawGameOverScreen(const Game *game)
{
	DrawPlayfield(game);
	DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.4f));

	Rectangle panel = CenteredPanel(400.0f);
	DrawPanel(panel);
	int y = (int)panel.y;

	DrawTextCentered("Game Over", y + 30, 56, TITLE_COLOR);
	DrawTextCentered(TextFormat("SCORE: %d", GetScore()), y + 105, 36, BLACK);
	if (game->newHighScore)
	{
		DrawTextCentered("NEW HIGH SCORE!", y + 150, 24, DARKGREEN);
	}
	else
	{
		DrawTextCentered(TextFormat("BEST: %d", GetHighScore()), y + 150, 24, DARKGRAY);
	}

	int secondsPlayed = (int)game->playTime;
	DrawTextCentered(TextFormat("Level %d  -  %d:%02d played", game->level, secondsPlayed / 60, secondsPlayed % 60),
	                 y + 190, 20, GRAY);
	DrawMenu(&game->gameOverMenu);
}

void GameDraw(void)
{
	ClearBackground(RAYWHITE);

	switch (GetGameState())
	{
		case GAME_STATE_MENU:
			DrawMainMenuScreen(&s_game);
			break;
		case GAME_STATE_HELP:
			DrawHelpScreen(&s_game);
			break;
		case GAME_STATE_PLAYING:
			DrawPlayfield(&s_game);
			break;
		case GAME_STATE_PAUSED:
			DrawPausedScreen(&s_game);
			break;
		case GAME_STATE_GAME_OVER:
			DrawGameOverScreen(&s_game);
			break;
	}
}
