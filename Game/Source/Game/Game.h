#pragma once
#include "../..//Libraries/Framework/Source/FrameworkPCH.h"

class Game : public fw::GameCore
{
public:
    Game(fw::Framework* fw);
    ~Game();

    void Init() override;

    void Update(double delta) override;
    void Draw() override;

private:
    double m_Col;

    GLuint m_VBO;
    fw::ShaderProgram* m_pShaderProgram;

    float m_fXOffset;

};//End Class