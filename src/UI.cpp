#include "UI.h"

void UISetHovered(UIState *state, UI_ID id) { state->hovered = id; }

void UISetActive(UIState *state, UI_ID id) { state->active = id; }

void UISetInactive(UIState *state) { state->active = 0; }

bool IsPointInRectangle(Vector2 point, Rectangle rect);

void UIBegin(UIState *state) {
	state->mousePos = GetMousePosition();
	state->mouseDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	state->hovered = 0;
}

void UIEnd(UIState *state) {
	if (!state->mouseDown && state->active != 0) {
		UISetInactive(state);
	}
}

void UIText(const char *text, Vector2 position) {}

bool UIButton(UIState *state, UI_ID id, Rectangle bounds, const char *text) {
	bool clicked = false;

	if (IsPointInRectangle(state->mousePos, bounds)) {
		UISetHovered(state, id);
	}

	if (state->active == id) {
		if (!state->mouseDown) {
			if (state->hovered == id) {
				clicked = true;
			}
			UISetInactive(state);
		}
	} else if (state->hovered == id) {
		if (state->mouseDown) {
			UISetActive(state, id);
		}
	}

	Color color = GRAY;
	if (state->active == id)
		color = DARKGRAY;
	else if (state->hovered == id)
		color = LIGHTGRAY;

	DrawRectangleRec(bounds, color);
	DrawRectangleLinesEx(bounds, 2, BLACK);
	int fontSize = 20;
	int textWidth = MeasureText(text, fontSize);
	int textX = (int)(bounds.x + (bounds.width - textWidth) / 2.0f);
	int textY = (int)(bounds.y + (bounds.height - fontSize) / 2.0f);
	DrawText(text, textX, textY, fontSize, BLACK);

	return clicked;
}

bool IsPointInRectangle(Vector2 point, Rectangle rect) {
	return point.x > rect.x && point.x < rect.x + rect.width &&
		   point.y > rect.y && point.y < rect.y + rect.height;
}
