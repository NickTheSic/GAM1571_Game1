#include "Game.h"
#include "../Mesh/Mesh.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;
	m_Mesh2 = nullptr;
    m_VBO = 0;

    m_xPos = 0.0f;
    m_yPos = 0.0f;


}

Game::~Game()
{
	delete m_pShaderProgram;
	delete m_Mesh2;
}

void Game::Init()
{
      m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

      glGenBuffers(1, &m_VBO);
      glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

      VertexFormat attribs[] =
      {
          VertexFormat(-0.5, 0.0, 255, 0, 0, 255),
          VertexFormat(0.0, 0.5, 0, 255, 0, 255),
          VertexFormat(0.5, 0.0, 0, 0, 255, 255),
      };

      glBufferData(GL_ARRAY_BUFFER, sizeof(attribs), attribs, GL_STATIC_DRAW);

	 //unsigned int Indices1[] = { 0,1,2 };

     VertexFormat attribs2[] =
     {
         VertexFormat(-0.9, -0.9, 255, 0, 0, 255),
         VertexFormat(-0.2, -0.5, 0, 255, 0, 255),
         VertexFormat(-0.5, 0.0, 0, 0, 255, 255),
     };

	 m_Mesh2 = new Mesh(attribs2, sizeof(attribs2) / sizeof(attribs2));

}

void Game::Update(double delta)
{
    if (m_pFramework->IsKeyDown(VK_UP))
        m_yPos -= SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_DOWN))
        m_yPos += SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_LEFT))
        m_xPos += SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_RIGHT))
        m_xPos -= SPEED * delta;
}

void Game::Draw()
{
    glLineWidth(2);
	
    glClearColor(0.0, 0.2, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_Mesh2->Draw(m_pShaderProgram);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    
    GLint loc = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Position");
    glEnableVertexAttribArray(loc);
    glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 12, (void*)0);
	
    GLint locCol = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Color");
    if (locCol != -1)
    {
        glEnableVertexAttribArray(locCol);
        glVertexAttribPointer(locCol, 4, GL_UNSIGNED_BYTE, GL_TRUE, 12, (void*)8);
    }
    
    GLint xOffsetLoc = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_xOffset");
    glUniform1f(xOffsetLoc, m_xPos);
    
    GLint yOffsetLoc = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_yOffset");
    glUniform1f(yOffsetLoc, m_yPos);
    
    glUseProgram(m_pShaderProgram->GetProgram());
    
    glDrawArrays(GL_TRIANGLE_FAN, 0, 3);

}
