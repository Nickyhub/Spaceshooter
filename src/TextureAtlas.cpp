#include "TextureAtlas.h"

Rectangle TextureAtlas::extractRectangle(int xPosition, int yPosition,
										 int widthInTiles, int heightInTiles) {
	Rectangle result;

	result.x = (float)xPosition * this->tilewidth;
	result.y = (float)yPosition * this->tileheight;
	result.width = (float)widthInTiles * this->tilewidth;
	result.height = (float)heightInTiles * this->tileheight;

	return result;
}
