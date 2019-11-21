#pragma once
#include "GamePCH.h"
#include "Tile.h"

class Map
{
protected:
    TileType* m_Layout;
    TileData* m_Properties;

    fw::iVec2 m_MapSize;
    fw::Vec2 m_TileSize;

    fw::Vec2 m_PlayerStart;

public:
    Map(char* file);
    virtual ~Map() {};

   void Draw(class Camera* cam);

   bool IsTileWalkable(fw::Vec2 worldpos);
};


//If you want this thrown and parsed by JSON I could probably get that done. I was just testing this to make sure my logic works
//I can change these values and it changes the map accordingly
static int MAP_WIDTH = 12;
static int MAP_HEIGHT = 8;
//
static GLuint LEVEL_1[] = 
{ 
	1,1,1,1,1,1,1,1,1,1,1,1,
	1,2,2,2,0,3,3,0,2,2,2,1,
	1,2,2,0,0,3,3,0,0,2,2,1,
	1,0,0,0,0,4,4,0,0,0,0,1,
	1,0,0,0,0,3,3,0,0,0,0,1,
    1,2,0,0,0,3,3,0,0,2,2,1,
    1,9,0,2,2,3,3,2,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,
};
