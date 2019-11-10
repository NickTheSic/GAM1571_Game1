#pragma once
#include "GamePCH.h"

class Tile : public GameObject
{
public:
	Tile(int index, Mesh* mesh, GLuint textureid, float radius = 0.5f);
	~Tile();



private:
	int m_Index;
};