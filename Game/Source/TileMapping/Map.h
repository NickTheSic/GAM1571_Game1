#pragma once
#include "GamePCH.h"

class Map
{
public:

private:

};


//If you want this thrown and parsed by JSON I could probably get that done. I was just testing this to make sure my logic works
//I can change these values and it changes the map accordingly
static int MAP_WIDTH = 7;
static int MAP_HEIGHT = 4;

static GLuint LEVEL_1[] = { 0,0,1,1,0,0,0,
							0,1,0,0,1,0,0,
							1,0,0,0,0,1,1,
							1,1,1,0,0,0,1};
