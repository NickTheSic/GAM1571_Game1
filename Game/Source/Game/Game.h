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

    GLuint m_VBO;

    float m_xPos, m_yPos;
    const float SPEED = 1;

	Mesh* m_Mesh;

};//End Class