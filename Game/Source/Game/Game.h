#pragma once
#include "../..//Libraries/Framework/Source/FrameworkPCH.h"

typedef unsigned char uchar;

struct VertexFormat
{
    float x, y;
    unsigned char r, g, b, a;
    
    VertexFormat(float ax, float ay, uchar ar, uchar ag, uchar ab, uchar aa)
    {
        x = ax;
        y = ay;
        r = ar;
        g = ag;
        b = ab;
        a = aa;
    }
};

class Game : public fw::GameCore
{
public:
    Game(fw::Framework* fw);
    ~Game();

    void Init() override;

    void Update(double delta) override;
    void Draw() override;

private:
    fw::ShaderProgram* m_pShaderProgram;

    GLuint m_VBO;

    float m_xPos, m_yPos;
    const float SPEED = 1;

	fw::Mesh* m_Mesh1;
	fw::Mesh* m_Mesh2;

};//End Class