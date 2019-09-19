#include "Game.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_Col = 0.0;

    m_VBO = 1;
    m_fXOffset = 0.0f;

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
    if (m_pFramework->IsKeyDown(VK_LEFT))
        m_Col += delta;

    m_fXOffset = sinf(m_Col);
}

void Game::Draw()
{
    glLineWidth(10);

    glClearColor(0.0, 0, 0.5f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    GLint loc = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Position");
    glEnableVertexAttribArray(loc);
    glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);

    glUseProgram(m_pShaderProgram->GetProgram());

    GLint locXOffset = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_xOffset");
    glUniform1f(locXOffset, m_fXOffset);

    glDrawArrays(GL_LINES, 0, 4);

}
