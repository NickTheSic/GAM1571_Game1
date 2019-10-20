#pragma once
#include "..//GamePCH.h"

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
    void DrawScene();

	GameObject* AddEnemyObject();

private:
    fw::ShaderProgram* m_pShaderProgram;

    float m_xPos, m_yPos;
    const float SPEED = 1;

	Mesh* m_pCircleMesh;
	Mesh* m_pTriangleMesh;
	Mesh* m_pSquareMesh;
	Mesh* m_pBGMesh;

	class AnInputController* PlayerAIC;

	GameObject* m_pPlayer;
	GameObject* m_pEnemy;
	GameObject* m_pGoal;
	GameObject* m_Bg;

	std::vector<GameObject*> m_GameObjects;

};//End Class