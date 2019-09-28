#pragma once
#include "../..//Libraries/Framework/Source/FrameworkPCH.h"

class Mesh;
struct VertexFormat;

class Game : public fw::GameCore
{
public:
    Game(fw::Framework* fw);
    ~Game();

    void Init() override;

    void OnEvent(fw::Event* e);
    void Update(double delta) override;
    void Draw() override;

private:
    fw::ShaderProgram* m_pShaderProgram;

    float m_xPos, m_yPos;
    const float SPEED = 1;

	Mesh* m_Mesh;

	Mesh* m_Grass;
	Mesh* m_OutlineGrass;
	Mesh* m_Star;
};//End Class