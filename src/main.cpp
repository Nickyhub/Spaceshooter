#include <raylib.h>
#include <raymath.h>

#include "Game.h"
#include "UI.h"

#include <math.h>

int calculateCurrentShipIndex(Vector2 mousePos, int tileWidth, int tileHeight,
							  int atlasX);

void drawCurrentlyChoseShipRect(int shipIndex, int tileWidth, int tileHeight,
								int atlasX, int atlasY);

int main(void) {
	// Initialization
	//--------------------------------------------------------------------------------------
	const int screenWidth = 1280;
	const int screenHeight = 720;

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(screenWidth, screenHeight, "Spaceshooter");

	SetTargetFPS(60);

	SetExitKey(0);
	bool exitWindow = false;
	bool game_running = true;

	const double block_down_interval = 0.4;

	Game game;
	UIState state;

	int menuButtonWidth = 200, menuButtonHeight = 50;

	Texture2D ships = LoadTexture("assets/choosableShips.png");
	int shipAtlasX = 200;
	int shipAtlasY = 200;
	int currentlyChosenShipIndex = 0;

	initializeGame(&game, screenWidth, screenHeight, currentlyChosenShipIndex);

	// Main game loop
	while (!exitWindow) {
		if (IsKeyPressed(KEY_ESCAPE) || WindowShouldClose()) {
			exitWindow = true;
		}

		double dt = GetFrameTime();

		Rectangle dest;
		dest.x = 100;
		dest.y = 100;
		dest.width = 32;
		dest.height = 32;

		switch (game.state) {
			case PLAYING: {

				handleGameInput(&game, dt);

				updateGame(&game, dt);
				renderGame(&game);
				if (IsKeyPressed(KEY_M)) {
					resetGame(&game);
					game.state = IN_MENU;
				}
				break;
			}
			case GAME_OVER: {
				renderGameOverScreen(&game);
				break;
			}
			case IN_MENU: {
				UIBegin(&state);
				Rectangle rect;
				rect.x = screenWidth / 2 - menuButtonWidth / 2;
				rect.y = screenHeight / 2 - menuButtonHeight / 2 - 100;
				rect.width = menuButtonWidth;
				rect.height = menuButtonHeight;

				if (UIButton(&state, 1, rect, "PLAY")) {
					game.state = PLAYING;
				}

				rect.y += menuButtonHeight + 30; // Padding
				if (UIButton(&state, 2, rect, "CHOOSE SHIP")) {
					game.state = CHOOSE_SHIP_MENU;
				}

				BeginDrawing();
				ClearBackground(BLACK);
				const char *title = "SPACESHOOTER";
				DrawText(title, screenWidth / 2 - MeasureText(title, 140) / 2,
						 screenHeight / 2 - 300, 140, WHITE);
				UIEnd(&state);
				EndDrawing();
				break;
			}
			case CHOOSE_SHIP_MENU: {
				UIBegin(&state);
				Rectangle rect;
				rect.x = 20;
				rect.y = 20;
				rect.width = 60;
				rect.height = 40;
				if (UIButton(&state, 3, rect, "BACK")) {
					game.state = IN_MENU;
				}
				BeginDrawing();
				ClearBackground(BLACK);
				DrawTexture(ships, 200, 200, WHITE);

				int currentShipIndex = calculateCurrentShipIndex(
					state.mousePos, 128, 128, shipAtlasX);

				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
					currentShipIndex >= 0 && currentShipIndex < 4) {
					currentlyChosenShipIndex = currentShipIndex;
					resetPlayer(&game, currentlyChosenShipIndex);
				}

				if (currentlyChosenShipIndex != -1) {
					drawCurrentlyChoseShipRect(currentlyChosenShipIndex, 128,
											   128, shipAtlasX, shipAtlasY);
				}

				const char *c = "CHOOSE YOUR SHIP!";
				DrawText(c, screenWidth / 2 - MeasureText(c, 80) / 2, 100, 80,
						 BLUE);
				UIEnd(&state);
				EndDrawing();
			}
		}
	}

	CloseWindow();

	return 0;
}

void drawCurrentlyChoseShipRect(int shipIndex, int tileWidth, int tileHeight,
								int atlasX, int atlasY) {
	if (shipIndex >= 0) {

		Rectangle rect;
		rect.width = tileWidth;
		rect.height = tileHeight;
		rect.y = atlasY;
		rect.x = atlasX + tileWidth * shipIndex;

		DrawRectangleLinesEx(rect, 3, WHITE);
	}
}

int calculateCurrentShipIndex(Vector2 mousePos, int tileWidth, int tileHeight,
							  int atlasX) {

	// Bounds checking is handled outside Index might be negative etc.
	return (mousePos.x - atlasX) / tileWidth;
}