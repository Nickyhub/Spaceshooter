#pragma once

#include <raylib.h>

typedef struct Player {
	Vector2 origin;

	float rotation;
	Rectangle rect;
	int health = 100;
	int maxHealth = 100;
	float speed = 500.0f;
} Player;