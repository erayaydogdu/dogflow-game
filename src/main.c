#include <math.h>
#include <stdlib.h>
#include <time.h>

#include "raylib.h"

#include "bed.h"
#include "bone.h"
#include "defines.h"
#include "dogs.h"
#include "game.h"

int main(void)
{
	int exitCode = EXIT_FAILURE;

	SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
	SetExitKey(KEY_NULL);  // Esc pauses instead of quitting; quit via the menu or the window's close button
	SetTargetFPS(TARGET_FPS);
	SetRandomSeed((unsigned int)time(NULL));

	if (!BedInit()) goto cleanup;
	if (!BoneInit()) goto cleanup;
	if (!DogsInit()) goto cleanup;

	GameInit();

	while (!WindowShouldClose() && !GameShouldQuit())
	{
		GameUpdate(fminf(GetFrameTime(), MAX_FRAME_TIME));

		BeginDrawing();
		GameDraw();
		EndDrawing();
	}

	exitCode = EXIT_SUCCESS;

cleanup:
	// release in reverse order of acquisition; each Shutdown is safe if its Init failed
	DogsShutdown();
	BoneShutdown();
	BedShutdown();
	CloseWindow();
	return exitCode;
}
