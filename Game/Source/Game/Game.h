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

    GLuint m_TextureID1;
    GLuint m_TextureID2;


	class TileData* m_TileData[TileType::NUMTYPES]; //Not sure how to do this yet by passing in the number of types
								// I could have done it but it didn't seem like the most effective way

	//Private Game functions
	void DrawScene(Camera* cam);

	bool CheckObjectRadius(GameObject* p, GameObject* o);

};//End Class