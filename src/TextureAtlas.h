#pragma once

#include <raylib.h>

typedef struct TextureAtlas {
	TextureAtlas() : tilewidth(0), tileheight(0) {}
	TextureAtlas(int tileheight, int tilewidth) {
		this->tileheight = tileheight;
		this->tilewidth = tilewidth;
	}

	Rectangle extractRectangle(int xPosition, int yPosition, int widthInTiles,
							   int heightInTiles);

	int tileheight;
	int tilewidth;
} TextureAtlas;