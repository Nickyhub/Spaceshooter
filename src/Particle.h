#pragma once

#include <raylib.h>

typedef struct Particle {
	Vector2 position;
	Vector2 velocity;

	float size;
	float life;
	float maxLife;

} Particle;
