#ifndef MENU_H_
#define MENU_H_

/** Returned by UpdateMenu() when no item was activated this frame. */
#define MENU_NO_SELECTION (-1)

/** A vertical list of selectable text items, centered horizontally. */
typedef struct Menu
{
	const char *const *items;  /**< Item labels. Not owned; must outlive the menu. */
	int itemCount;
	int selected;              /**< Highlighted item, 0..itemCount-1. */
	int top;                   /**< Y of the first item, pixels. */
} Menu;

/**
 * Handles keyboard (Up/Down/W/S + Enter/Space) and mouse (hover + click) input.
 * @return Index of the item activated this frame, or MENU_NO_SELECTION.
 */
int UpdateMenu(Menu *menu);

/** Draws the menu, highlighting the selected item. */
void DrawMenu(const Menu *menu);

#endif
