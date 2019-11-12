#pragma once
#include "GamePCH.h"

enum TileType //THESE ARE just the textures I have now.  Unable to use a enum class as the type
{
	Empty = 0,
	Rock,
	Tree,
	Water,
	Bridge,

	NUMTYPES,
};

struct TileData //Currently  being set up fully but I think I have the basis of it working
{
public:
	TileData(Mesh* sprite, GLuint textid, TileType type, bool Walkable = false);
	~TileData();

	Mesh* Sprite;
	GLuint Texture;
	TileType m_Type;
	uint8 Flags;


	/*****Used for setting up frames maybe *****/

	//void UseFramesSetup(int height, int width);
	//void SetFrame(int x, int y);
	//void SetFrame(fw::iVec2 frame);

	//int HeightFrames;
	//int WidthFrames;
	//fw::iVec2 Position;
	//fw::iVec2 Scale;
};

class Tile : public GameObject
{
public:
	Tile(TileData* data);
	~Tile();

	TileData* GetData();

	void Draw(fw::ShaderProgram* sp, class Camera* cam) override;

private:
	TileData* m_TileData; 
	Mesh* dbg_Point;
};