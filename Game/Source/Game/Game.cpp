#include "Game.h"

Game::Game()
{
    m_Col = 0.0;

    m_VBO = 1;

    m_pShaderProgram = nullptr;
}

Game::~Game()
{

}

void Game::Init()
{
    

    m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

    // Generate a buffer for our vertex attributes.
    glGenBuffers(1, &m_VBO);
    // m_VBO is a GLuint.
   // Set this VBO to be the currently active one.
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    // Define our positions.
    float attribs[] = { -0.3f, -0.3f, 
                        0.f, 0.3f,
                        0.3f, -0.3f,
                        -0.2f, -0.7f };
    // Copy our attribute data into the VBO.
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 8, attribs, GL_STATIC_DRAW);

}

void Game::Update(double delta)
{
    //m_Col += delta;

    if (m_Col > 4)
        m_Col -= 4.0;
}

void Game::Draw()
{
    glLineWidth(10);
    //if (m_Col < 1)
        glClearColor(m_Col, 0, 0.5f, 1.0f);

    //else if (m_Col > 1 && m_Col < 2)
    //    glClearColor(1.0f, (m_Col - 1.0), 0.5f, 1.0f);
    //
    //else if (m_Col > 2 && m_Col < 3)
    //    glClearColor(1.0f, (3.0 - m_Col), 0.5f, 1.0f);
    //
    //else if (m_Col > 3 && m_Col < 4)
    //    glClearColor(4.0f - m_Col, 0.0f, 0.5f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    GLint loc = 0;

    glEnableVertexAttribArray(loc);

    glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);

    glDrawArrays(GL_LINES, 0, 4);

}
