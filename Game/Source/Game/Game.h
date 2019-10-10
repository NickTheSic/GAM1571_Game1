#pragma once
#include "..//GamePCH.h"

class Mesh;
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

private:
    fw::ShaderProgram* m_pShaderProgram;

    float m_xPos, m_yPos;
    const float SPEED = 1;

    class Player* m_pPlayer;
    class Star* m_pStar;
    class Grass* m_pGrass;
    
    Mesh* m_Circle;

};//End Class