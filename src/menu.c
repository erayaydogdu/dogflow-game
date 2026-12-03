#include "menu.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

#include "raylib.h"

#include "defines.h"

#define MENU_FONT_SIZE 32
#define MENU_ITEM_WIDTH 320
#define MENU_ITEM_HEIGHT 48
#define MENU_ITEM_PADDING 4  /* vertical gap between highlighted items, pixels */

static const Color MENU_HIGHLIGHT_COLOR = { 230, 126, 34, 255 };

static Rectangle MenuItemBounds(const Menu *menu, int index)
{
	return (Rectangle){
		(SCREEN_WIDTH - MENU_ITEM_WIDTH) / 2.0f,
		(float)(menu->top + index * MENU_ITEM_HEIGHT),
		(float)MENU_ITEM_WIDTH,
		(float)(MENU_ITEM_HEIGHT - MENU_ITEM_PADDING)
	};
}

int UpdateMenu(Menu *menu)
{
	assert(menu != NULL);
	assert(menu->itemCount > 0);

	if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
	{
		menu->selected = (menu->selected + 1) % menu->itemCount;
	}
	if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
	{
		menu->selected = (menu->selected + menu->itemCount - 1) % menu->itemCount;
	}

	Vector2 mouse = GetMousePosition();
	Vector2 mouseDelta = GetMouseDelta();
	bool mouseMoved = mouseDelta.x != 0.0f || mouseDelta.y != 0.0f;

	for (int i = 0; i < menu->itemCount; i++)
	{
		if (!CheckCollisionPointRec(mouse, MenuItemBounds(menu, i))) continue;

		if (mouseMoved)
		{
			menu->selected = i;
		}
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			menu->selected = i;
			return i;
		}
	}

	if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_SPACE))
	{
		return menu->selected;
	}
	return MENU_NO_SELECTION;
}

void DrawMenu(const Menu *menu)
{
	assert(menu != NULL);

	for (int i = 0; i < menu->itemCount; i++)
	{
		Rectangle bounds = MenuItemBounds(menu, i);
		bool selected = i == menu->selected;

		if (selected)
		{
			DrawRectangleRounded(bounds, 0.4f, 8, MENU_HIGHLIGHT_COLOR);
		}

		const char *label = menu->items[i];
		int textX = (int)(bounds.x + bounds.width / 2.0f) - MeasureText(label, MENU_FONT_SIZE) / 2;
		int textY = (int)(bounds.y + bounds.height / 2.0f) - MENU_FONT_SIZE / 2;
		DrawText(label, textX, textY, MENU_FONT_SIZE, selected ? WHITE : DARKGRAY);
	}
}
