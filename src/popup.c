#include "popup.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "defines.h"

#define POPUP_MAX_COUNT 16
#define POPUP_TEXT_SIZE 32
#define POPUP_DURATION 0.9f      /* seconds */
#define POPUP_RISE_SPEED 60.0f   /* pixels/second */
#define POPUP_FONT_SIZE 28

typedef struct Popup
{
	char text[POPUP_TEXT_SIZE];
	Vector2 position;  /* center, screen pixels */
	Color color;
	float age;         /* seconds since spawn */
	bool active;
} Popup;

static Popup s_popups[POPUP_MAX_COUNT];

void ResetPopups(void)
{
	for (int i = 0; i < ARRAY_COUNT(s_popups); i++)
	{
		s_popups[i].active = false;
	}
}

static Popup *FindPopupSlot(void)
{
	Popup *oldest = &s_popups[0];
	for (int i = 0; i < ARRAY_COUNT(s_popups); i++)
	{
		if (!s_popups[i].active) return &s_popups[i];
		if (s_popups[i].age > oldest->age) oldest = &s_popups[i];
	}
	return oldest;
}

void SpawnPopup(const char *text, Vector2 position, Color color)
{
	assert(text != NULL);

	Popup *popup = FindPopupSlot();
	snprintf(popup->text, sizeof popup->text, "%s", text);
	popup->position = position;
	popup->color = color;
	popup->age = 0.0f;
	popup->active = true;
}

void UpdatePopups(float deltaTime)
{
	for (int i = 0; i < ARRAY_COUNT(s_popups); i++)
	{
		Popup *popup = &s_popups[i];
		if (!popup->active) continue;

		popup->age += deltaTime;
		popup->position.y -= POPUP_RISE_SPEED * deltaTime;
		if (popup->age >= POPUP_DURATION)
		{
			popup->active = false;
		}
	}
}

void DrawPopups(void)
{
	for (int i = 0; i < ARRAY_COUNT(s_popups); i++)
	{
		const Popup *popup = &s_popups[i];
		if (!popup->active) continue;

		float alpha = 1.0f - popup->age / POPUP_DURATION;
		int x = (int)popup->position.x - MeasureText(popup->text, POPUP_FONT_SIZE) / 2;
		int y = (int)popup->position.y - POPUP_FONT_SIZE / 2;
		DrawText(popup->text, x, y, POPUP_FONT_SIZE, Fade(popup->color, alpha));
	}
}
