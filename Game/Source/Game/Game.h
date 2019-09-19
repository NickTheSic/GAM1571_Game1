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

    GLuint m_CBO;

    float m_fXOffset;

};//End Class