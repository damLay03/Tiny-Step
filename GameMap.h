#pragma once

#include "GameConfig.h"
#include "Texture.h"

class TileMat : public Texture
{
public:
	TileMat() { ; }
	~TileMat() { ; }
};

class GameMap
{
public:
	GameMap() { gMap.fileName = nullptr; }
	~GameMap() { ; }
	void reset();
	bool loadMap(const char* name);
	bool loadTiles(SDL_Renderer* screen, const char* folder);
	void clean();
	void drawMap(SDL_Renderer* screen);
	Map getMap() const { return gMap; }
	void setMap(Map& mapData) { gMap = mapData; }
private:
	Map gMap;
	TileMat gTileMap[MAX_TILES];
};