#pragma once
#include "..//GamePCH.h"

class Mesh;
class GameObject;
class Sprite;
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

	GameObject* AddEnemyObject();

private:
    fw::ShaderProgram* m_pShaderProgram;

    float m_xPos, m_yPos;
    const float SPEED = 1;

	//Meshes declared here
	Mesh* m_pCircleMesh;
	Mesh* m_pTriangleMesh;
	Mesh* m_pSquareMesh;
	Mesh* m_pBGMesh;
	Mesh* m_pMiniMapOutline;

	class AnInputController* PlayerAIC;
	class Camera* MainCam;
	Camera* MiniMap;

	//Game Objects
	GameObject* m_pPlayer;
	GameObject* m_pGoal;
	GameObject* m_Bg;

	std::vector<GameObject*> m_GameObjects;

    GLuint m_TextureID1;
    GLuint m_TextureID2;

   //Sprite* m_AngrySprite;
   //Sprite* m_HappySprite;

	//Private Game functions
	void DrawScene(Camera* cam);
	void NextLevel();
	void ResetLevel();
	bool CheckObjectRadius(GameObject* p, GameObject* o);

};//End Class