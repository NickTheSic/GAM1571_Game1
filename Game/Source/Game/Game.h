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
	void CheckCollision() override;


private:
    float SINGFORME;
    fw::ShaderProgram* m_pShaderProgram;

	class Camera* MainCam;

    Mesh* m_Mesh;

	std::vector<GameObject*> m_GameObjects;

    GLuint m_TextureID1;
    GLuint m_TextureID2;

	//Private Game functions
	void DrawScene(Camera* cam);

	bool CheckObjectRadius(GameObject* p, GameObject* o);

};//End Class