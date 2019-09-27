#include "Game.h"
#include "../Mesh/Mesh.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;
	m_Mesh = nullptr;
    m_VBO = 0;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
	delete m_pShaderProgram;
	delete m_Mesh;
}

void Game::Init()
{
      m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

      glGenBuffers(1, &m_VBO);
      glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

      VertexFormat attribs[] =
      {
          VertexFormat(-0.5f, 0.0f, 255, 0, 0, 255),
          VertexFormat(-0.5f, 0.5f, 0, 255, 0, 255),
          VertexFormat(0.5f, 0.5f, 100,0,10,255),
          VertexFormat(0.5f, 0.0f, 0, 0, 255, 255),
      };

     VertexFormat attribs2[] =
     {
         VertexFormat(-0.9f, -0.9f, 255, 0, 0, 255),
         VertexFormat(-0.2f, -0.5f, 0, 255, 0, 255),
         VertexFormat(-0.5f, 0.0f, 0, 0, 255, 255),
        VertexFormat(-0.3f,-0.2f, 100,100,250,255),
     };

	 m_Mesh = new Mesh(attribs2, sizeof(attribs2) / sizeof(attribs2[0]));

}

float Clampf(float n, float min, float max)
{
    if (n < min)
        return min;
    if (n > max)
        return max;
    return n;
}

void Game::Update(double delta)
{
    wglSwapInterval(0);

    if (m_pFramework->IsKeyDown(VK_UP))
        m_yPos -= SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_DOWN))
        m_yPos += SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_LEFT))
        m_xPos += SPEED * delta;
    if (m_pFramework->IsKeyDown(VK_RIGHT))
        m_xPos -= SPEED * delta;

    //m_xPos = Clampf(m_xPos, -1.0f, 1.0f);
    //m_yPos = Clampf(m_yPos, -1.0f, 1.0f);

}

void Game::Draw()
{
    glLineWidth(3);
	
    glClearColor(0.0, 0.2, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    //glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    //
    //GLint loc = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Position");
    //glEnableVertexAttribArray(loc);
    //glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 12, (void*)0);
	//
    //GLint locCol = glGetAttribLocation(m_pShaderProgram->GetProgram(), "a_Color");
    //if (locCol != -1)
    //{
    //    glEnableVertexAttribArray(locCol);
    //    glVertexAttribPointer(locCol, 4, GL_UNSIGNED_BYTE, GL_TRUE, 12, (void*)8);
    //}
    //
    //GLint xOffsetLoc = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_xOffset");
    //glUniform1f(xOffsetLoc, m_xPos);
    //
    //GLint yOffsetLoc = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_yOffset");
    //glUniform1f(yOffsetLoc, m_yPos);
    //
    //glUseProgram(m_pShaderProgram->GetProgram());
    //
    //glDrawArrays(GL_LINE_LOOP, 0, 4);

    m_Mesh->SetMeshWorldPosition(CDT::Vec2(0.5f, 0.5f));
    m_Mesh->Draw(m_pShaderProgram);

    m_Mesh->SetMeshWorldPosition(CDT::Vec2(-0.5f, -0.5f));
    m_Mesh->Draw(m_pShaderProgram);

    m_Mesh->SetMeshWorldPosition(CDT::Vec2(m_xPos, m_yPos));
    m_Mesh->Draw(m_pShaderProgram);
}

void Game::OnEvent(fw::Event* e)
{

}