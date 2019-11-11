#include "GamePCH.h"
#include "Tile.h"

/*TileData files*/
TileData::TileData(Mesh* sprite, GLuint textid, TileType type)
{
	Sprite = sprite;
	Texture = textid;
	m_Type = type;
}

TileData::~TileData()
{

}



/*Start of the TILE cpp*/

Tile::Tile(TileData* data) : GameObject(data->Sprite, data->Texture)
{
	m_TileData = data;
}

Tile::~Tile()
{

}
