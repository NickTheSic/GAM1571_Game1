#pragma once
#include "..//GamePCH.h"
#include "TileMapping/Tile.h"

class Mesh;
class GameObject;
struct VertexFormat;

class Game : public fw::GameCore
{
public:
    Game(fw::Framework* fw);
    ~Game();

    void Init() override;

    void OnEvent(fw::Event* e);
    void Update(float delta) override;
    void Draw() override;
	void CheckCollision() override;


private:
    fw::ShaderProgram* m_pShaderProgram;

	class Camera* MainCam;

    Mesh* m_Mesh;

	std::vector<GameObject*> m_GameObjects;
	std::vector<Tile*> m_Tiles;
    class Map* m_Map;
	int playerLocationIndex;
    class Player* p;

	GLuint TextureData[TileType::NUMTYPES];
	GLuint PlayerTexture; //Maybe I could add this to thhe tiles? there will only be the one

	class TileData* m_TileData[TileType::NUMTYPES]; 

	//Private Game functions
	void DrawScene(Camera* cam);

	bool CheckObjectRadius(GameObject* p, GameObject* o);

};//End Class