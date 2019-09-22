#include "Game.h"
#include "../Mesh/Mesh.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;
	m_Mesh1 = nullptr;
	m_Mesh2 = nullptr;
}

Game::~Game()
{
	delete m_ShaderProgram;
	delete m_Mesh1;
	delete m_Mesh2;
}

void Game::Init()
{
      m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	  Vertex attributes1[] = { fw::Vector2(0.3f,0.3f), fw::Vector2(-0.3f,0.3f), fw::Vector2(0.3,-0.3), fw::Vector2(0.5,-0.4)};

	  m_Mesh1 = new Mesh(attributes1, 4, )

}

void Game::Update(double delta)
{
    if (m_pFramework->IsKeyDown(VK_LEFT))
        m_fXOffset += 1 * delta;

    if (m_pFramework->IsKeyDown(VK_RIGHT))
        m_fXOffset -= 1 * delta;

    m_Col += delta;
}

void Game::Draw()
{
    //glLineWidth(2);
	//
    //glClearColor(1.0, 0.8, 0.5f, 1.0f);
    //glClear(GL_COLOR_BUFFER_BIT);
	//
    //glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    //GLint loc = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Position");
    //glEnableVertexAttribArray(loc);
    //glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);
	//
    //glUseProgram(m_pShaderProgram->GetProgram());
	//
    //GLint locXOffset = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_xOffset");
    //glUniform1f(locXOffset, m_fXOffset);
	//
    //GLfloat color[] = { 0.9f,0.65f,0.5f,1.0f };
   	//
    //GLint fragColor = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_Color");
    //glUniform4fv(fragColor, 1, color);
    //
    //glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

}
