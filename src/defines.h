#ifndef DEFINES_H_
#define DEFINES_H_

/** Number of elements in a fixed-size array (not a pointer!). */
#define ARRAY_COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* Window */
#define SCREEN_WIDTH 1024  /* pixels */
#define SCREEN_HEIGHT 768
#define WINDOW_TITLE "Dogflow"
#define TARGET_FPS 60
#define MAX_FRAME_TIME 0.05f  /* seconds; clamps big frame spikes (e.g. window dragging) */

/* Files, relative to the working directory */
#define DOG_SPRITE_PATH "resources/dogs_sprite.png"
#define BONE_TEXTURE_PATH "resources/dog_bone.png"
#define BED_TEXTURE_PATH "resources/dog_bed.png"
#define HIGHSCORE_PATH "highscore.dat"

/* Dogs */
#define DOG_MAX_COUNT 16
#define DOG_DRAW_WIDTH 50  /* on-screen size in pixels */
#define DOG_DRAW_HEIGHT 50
#define DOG_SPRITE_COLUMNS 16
#define DOG_SPRITE_ROWS 3
#define DOG_SPRITE_COUNT (DOG_SPRITE_COLUMNS * DOG_SPRITE_ROWS)
#define DOG_SPRITE_ITEM_WIDTH 16  /* size of one dog in the sprite sheet, pixels */
#define DOG_SPRITE_ITEM_HEIGHT 16

/* Bone */
#define BONE_SOURCE_WIDTH 100
#define BONE_SOURCE_HEIGHT 41
#define BONE_DRAW_WIDTH (BONE_SOURCE_WIDTH / 2)
#define BONE_DRAW_HEIGHT (BONE_SOURCE_HEIGHT / 2)
#define BONE_BONUS_LIVES 1
#define BONE_BONUS_POINTS 300  /* awarded instead of a life when lives are already at MAX_LIVES */

/* Bed */
#define BED_SOURCE_WIDTH 100
#define BED_SOURCE_HEIGHT 100
#define BED_KEYBOARD_SPEED 700.0f  /* pixels/second */

/* Gameplay */
#define RUN_SPEED_MIN 100  /* pixels/second */
#define RUN_SPEED_MAX 400
#define INITIAL_LIVES 3
#define MAX_LIVES 5
#define POINTS_PER_DOG 100
#define BONE_SCORE_INTERVAL (10 * POINTS_PER_DOG)  /* a bone spawns every time the score passes a multiple of this */
#define GET_READY_TIME 1.5f  /* seconds before the first dog */

/* Difficulty: the level goes up every LEVEL_SCORE_STEP points */
#define LEVEL_SCORE_STEP 500
#define TIME_BETWEEN_DOGS 1.0f       /* seconds, at level 1 */
#define TIME_BETWEEN_DOGS_MIN 0.35f  /* seconds, fastest spawn rate */
#define TIME_BETWEEN_DOGS_STEP 0.07f /* seconds less per level */
#define DOG_SPEED_STEP 30.0f         /* extra pixels/second per level */
#define DOG_SPEED_BONUS_MAX 350.0f

/* Effects */
#define MISS_FLASH_DURATION 0.3f  /* seconds */

_Static_assert(DOG_MAX_COUNT > 0, "DOG_MAX_COUNT must be positive");
_Static_assert(RUN_SPEED_MIN <= RUN_SPEED_MAX, "RUN_SPEED_MIN must not exceed RUN_SPEED_MAX");
_Static_assert(BONE_SCORE_INTERVAL > 0, "BONE_SCORE_INTERVAL must be positive");
_Static_assert(LEVEL_SCORE_STEP > 0, "LEVEL_SCORE_STEP must be positive");
_Static_assert(INITIAL_LIVES <= MAX_LIVES, "INITIAL_LIVES must not exceed MAX_LIVES");

#endif
