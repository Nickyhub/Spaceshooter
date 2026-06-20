#pragma once
#include <raylib.h>

typedef struct Enemy {
	Rectangle source;
	Rectangle dest;
	Vector2 direction;

	float health = 2;
	float maxHealth = 2;
	float rotation = 0.0f;
	float speed = 250.0f;

	float enemyShootTimer = 1.0f;
	float enemyShootAccumulator = 0.0f;
} Enemy;