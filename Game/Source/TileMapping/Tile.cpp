#include "GamePCH.h"
#include "Tile.h"

/*TileData files*/
TileData::TileData(Mesh* sprite, GLuint textid, TileType type, bool walkable)
{
	Sprite = sprite;
	Texture = textid;
	m_Type = type;
	Flags = Flags | walkable;
}

TileData::~TileData()
{

}


/*Start of the TILE cpp*/

//Currently the GameObject is binding the Texture to the ShaderProgram

Tile::Tile(TileData* data) : GameObject(data->Sprite, data->Texture)
{
	m_TileData = data; 
	dbg_Point = new Mesh();
	dbg_Point->MakeCircle(0.05f);

	Type = GameObjectTypes::tile;
}

Tile::~Tile()
{
	SafeDelete(dbg_Point);
}

TileData* Tile::GetData()
{
	return m_TileData;
}

void Tile::Draw(fw::ShaderProgram* sp, Camera* cam)
{
	//Currently the GameObject is binding the Texture to the ShaderProgram
	GameObject::Draw(sp, cam); //so I can do some dumb stuff with the tile draw function if I want and then still call thje GameObject draw so I don't repeat code

	//Draw the dbg point
	dbg_Point->Draw(sp, GetPosition(), cam, GL_TRIANGLE_FAN);
}
