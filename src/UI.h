#pragma once

#include <raylib.h>

typedef int UI_ID;

typedef struct UIState {
	UI_ID hovered; // Currently hovered UI element
	UI_ID active;  // Currently pressed UI element

	Vector2 mousePos;
	bool mouseDown;
} UIState;

void UIText(const char *text, Vector2 position);

bool UIButton(UIState *state, UI_ID id, Rectangle bounds, const char *text);

void UIBegin(UIState *state);

void UIEnd(UIState *state);