#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameSpecificObjects/GAMEOBJECTTEST.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;
	m_Mesh = nullptr;
	m_Grass = nullptr;
    m_OutlineGrass = nullptr;
    m_Star = nullptr;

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

    m_pPlayer = new Player();
    m_pGrass = new Grass();
    m_pStar = new Star();

	////Set up the player points
	//fw::Vec2 playerPoints[] =
	//{
	//	//Body
	//	fw::Vec2(-0.3f,0.0f), //First Vertex
	//	fw::Vec2(-0.2f,0.0f),
	//	fw::Vec2(-0.2f,-0.2f),
	//	fw::Vec2(0.2f,-0.2f),
	//	fw::Vec2(0.2f, 0.0f),
	//	fw::Vec2(0.3f,0.0f),
	//	fw::Vec2(0.3f,0.1f),

	//	//Head
	//	fw::Vec2(0.2f,0.1f),
	//	fw::Vec2(0.25f, 0.2f),
	//	fw::Vec2(0.0, 0.7f),
	//	fw::Vec2(-0.25f,0.2f),
	//	fw::Vec2(-0.2f,.1f),

	//	fw::Vec2(-0.3f, 0.1f), //Last Vertex
	//};

	////Set up the colours to be used
	//fw::Colour colors[] =
	//{
	//	//Shirt Color
	//	fw::Colour(10,150,150,255),
	//	//Head Color
	//	fw::Colour(150,235,1),
	//	//BG Object colour,
	//	fw::Colour(0,240,10),
	//	//
	//	fw::Colour(0,0,0),
	//	//
	//	fw::Colour(250,200,220),

	//	fw::Colour(255,255,0),
	//};
 //   fw::Vec2 ZERO = fw::Vec2(0.0f, 0.0f);
	////Create the vertex data
	//VertexFormat attribs2[] =
	//{
 //       VertexFormat(ZERO, colors[0]),
	//	VertexFormat(playerPoints[0], colors[0]),
	//	VertexFormat(playerPoints[1], colors[0]),
	//	VertexFormat(playerPoints[2], colors[4]),
	//	VertexFormat(playerPoints[3], colors[4]),
	//	VertexFormat(playerPoints[4], colors[0]),
	//	VertexFormat(playerPoints[5], colors[0]),
	//	VertexFormat(playerPoints[6], colors[0]),
	//	VertexFormat(playerPoints[7], colors[0]),
	//	VertexFormat(playerPoints[7], colors[1]),
	//	VertexFormat(playerPoints[8], colors[1]),
	//	VertexFormat(playerPoints[9], colors[1]),
	//	VertexFormat(playerPoints[10], colors[1]),
	//	VertexFormat(playerPoints[11], colors[1]),
	//	VertexFormat(playerPoints[11], colors[0]),
	//	VertexFormat(playerPoints[12], colors[0]),
 //       VertexFormat(playerPoints[0], colors[0]),
	//};
	//Creat the mesh with the data above
	//m_Mesh = new Mesh(attribs2, sizeof(attribs2) / sizeof(attribs2[0]));

	/*fw::Vec2 grasspos[] =
	{
		fw::Vec2(-.08f, 0.0f),
		fw::Vec2(-0.05f, 0.1f),
		fw::Vec2(0.0f, 0.04f),
		fw::Vec2(0.05f, 0.08f),
		fw::Vec2(.07f, 0.0f),
	};

	VertexFormat grassvertex[] =
	{
		VertexFormat(grasspos[0], colors[2]),
		VertexFormat(grasspos[1], colors[2]),
		VertexFormat(grasspos[2], colors[2]),
		VertexFormat(grasspos[3], colors[2]),
		VertexFormat(grasspos[4], colors[2]),
	};

	m_Grass = new Mesh(grassvertex, sizeof(grassvertex) / sizeof(grassvertex[0]));
	VertexFormat grassoutlinevertex[] =
	{
		VertexFormat(grasspos[0], colors[3]),
		VertexFormat(grasspos[1], colors[3]),
		VertexFormat(grasspos[2], colors[3]),
		VertexFormat(grasspos[3], colors[3]),
		VertexFormat(grasspos[4], colors[3]),
	};
	m_OutlineGrass = new Mesh(grassoutlinevertex, sizeof(grassoutlinevertex) / sizeof(grassoutlinevertex[0]));*/
    
 //   fw::Vec2 starpoints[] =
	//{
	//	fw::Vec2(0.0,-0.1f),
	//	fw::Vec2(0.2f, -0.2f),
	//	fw::Vec2(0.1f, -0.1),
	//	fw::Vec2(0.2f, 0.0f),
	//	fw::Vec2(0.1f,0.0f),
	//	fw::Vec2(0.f, 0.1f),
	//	fw::Vec2(-0.1f, 0.0f),
	//	fw::Vec2(-0.2f, 0.0f),
	//	fw::Vec2(-0.1f, -0.1f),
	//	fw::Vec2(-0.2f,-0.2f),
	//};

	//VertexFormat starverts[] =
	//{
	//	VertexFormat(starpoints[0], colors[5]),
	//	VertexFormat(starpoints[1], colors[5]),
	//	VertexFormat(starpoints[2], colors[5]),
	//	VertexFormat(starpoints[3], colors[5]),
	//	VertexFormat(starpoints[4], colors[5]),
	//	VertexFormat(starpoints[5], colors[5]),
	//	VertexFormat(starpoints[6], colors[5]),
	//	VertexFormat(starpoints[7], colors[5]),
	//	VertexFormat(starpoints[8], colors[5]),
	//	VertexFormat(starpoints[9], colors[5]),
	//};

	//m_Star = new Mesh(starverts, sizeof(starverts) / sizeof(starverts[0]));
}

float Clampf(float n, float min, float max)
{
    if (n < min)
        return min;
    if (n > max)
        return max;
    return n;
}

void Game::Update(float delta)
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

}

void Game::Draw()
{
    glLineWidth(3);
	
    glClearColor(0.2f, 0.3f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    uint width = m_pFramework->GetWindowWidth();
    uint height = m_pFramework->GetWindowHeight();

    DrawScene();

}

void Game::DrawScene()
{
    m_pGrass->Draw(m_pShaderProgram);
    m_pPlayer->Draw(m_pShaderProgram);

    //m_Mesh->SetMeshWorldPosition(fw::Vec2(-0.8f, .8f));
    //m_Mesh->SetGLDrawType(GL_TRIANGLE_STRIP);
    //m_Mesh->Draw(m_pShaderProgram);

    //m_Mesh->SetMeshWorldPosition(fw::Vec2(-0.2f, .8f));
    //m_Mesh->SetGLDrawType(GL_LINE_LOOP);
    //m_Mesh->Draw(m_pShaderProgram);

    //m_Mesh->SetMeshWorldPosition(fw::Vec2(m_xPos, m_yPos));
    //m_Mesh->SetGLDrawType(GL_TRIANGLE_FAN);
    //m_Mesh->Draw(m_pShaderProgram);

    //int grassloop = 10;
    //for (int i = 1; i < grassloop; i++)
    //{
    //    float x = float(i);
    //    x /= (float)grassloop - 2;
    //    x -= 0.6f;
    //    x += 0.5f * ((float)i / (float)grassloop);
    //    m_Grass->SetMeshWorldPosition(fw::Vec2(x, 1.0f));
    //    m_Grass->SetGLDrawType(GL_TRIANGLE_FAN);
    //    m_Grass->Draw(m_pShaderProgram);
    //}
    //for (int i = 1; i < grassloop; i++)
    //{
    //    float x = float(i);
    //    x /= (float)grassloop - 2;
    //    x -= 0.6f;
    //    x += 0.5f * ((float)i / (float)grassloop);
    //    m_OutlineGrass->SetMeshWorldPosition(fw::Vec2(x, 1.0f));
    //    m_OutlineGrass->SetGLDrawType(GL_LINE_LOOP);
    //    m_OutlineGrass->Draw(m_pShaderProgram);
    //}

    //for (int i = 1; i < 6; i++)
    //{
    //    float x = float(i);
    //    x /= (float)6 - 2;
    //    x -= 0.6f;
    //    x += 0.5f * ((float)i / (float)6);
    //    m_Star->SetMeshWorldPosition(fw::Vec2(x, -.8f));
    //    m_Star->SetGLDrawType(GL_TRIANGLE_FAN);
    //    m_Star->Draw(m_pShaderProgram);
    //}
}

void Game::OnEvent(fw::Event* e)
{

}