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
	delete m_pShaderProgram;
	delete m_Mesh1;
	delete m_Mesh2;
}

void Game::Init()
{
      m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	  Vertex attributes1[] = { 
		  fw::Vector2(0.3f,0.3f), 
		  fw::Vector2(-0.3f,0.3f), 
		  fw::Vector2(0.3f,-0.3f), 
		  fw::Vector2(0.5f,-0.4f)
	  };

	  unsigned int Indices1[] = { 0,1,2,2,1,3 };

	  m_Mesh1 = new Mesh(attributes1, 4, &Indices1[0], 6, 0);

	  Vertex attributes2[] = {
		fw::Vector2(-0.9f,-0.9f),
		fw::Vector2(0.3f,-0.4f),
		fw::Vector2(0.65f,0.2f),
		fw::Vector2(-0.5f,-0.4f)
	  };

	  unsigned int Indices2[] = { 0,1,2,2,1,3 };

	  m_Mesh2 = new Mesh(attributes2, 4, &Indices2[0], 6, 1);

}

void Game::Update(double delta)
{

}

void Game::Draw()
{
    glLineWidth(2);
	
    glClearColor(1.0, 0.8, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    //glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    //GLint loc = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Position");
    //glEnableVertexAttribArray(loc);
    //glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 8, (void*)0);
	
    //glUseProgram(m_pShaderProgram->GetProgram());
	
    //GLint locXOffset = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_xOffset");
    //glUniform1f(locXOffset, m_fXOffset);
	
    GLfloat color[] = { 0.9f,0.65f,0.5f,1.0f };
   	
    GLint fragColor = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_Color");
    glUniform4fv(fragColor, 1, color);

	if (m_Mesh1 != nullptr)
		m_Mesh1->Draw(m_pShaderProgram);

	if (m_Mesh2 != nullptr)
		m_Mesh2->Draw(m_pShaderProgram);
    
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

}
