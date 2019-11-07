#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameObject/GameObject.h"
#include "Camera/Camera.h"
#include "AnInputController.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;

	m_pTriangleMesh = nullptr;
	m_pCircleMesh = nullptr;
	m_pSquareMesh = nullptr;
	m_pGoal = nullptr;
    m_pPlayer = nullptr;
	PlayerAIC = nullptr;
	m_Bg = nullptr;
	m_pBGMesh = nullptr;
	MainCam = nullptr;
	MiniMap = nullptr;
	m_pMiniMapOutline = nullptr;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
	SafeDelete(m_pTriangleMesh);
	SafeDelete(m_pSquareMesh);
	SafeDelete(m_pCircleMesh);
	SafeDelete(PlayerAIC);
	SafeDelete(m_pShaderProgram);
	SafeDelete(m_pBGMesh);
	SafeDelete(MainCam);
	SafeDelete(MiniMap);
	SafeDelete(m_pMiniMapOutline);
	SafeDelete(m_Bg);

	for (GameObject* go : m_GameObjects)
	{
		SafeDelete(go);
	}
}

void Game::Init()
{
    wglSwapInterval(0);

    //Load Textures
    m_TextureID1 = fw::LoadTexture("Data/Textures/Angry.png");
    m_TextureID2 = fw::LoadTexture("Data/Textures/Happy.png");

	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	int screenWidth = m_pFramework->GetWindowWidth();
	int screenHeight = m_pFramework->GetWindowHeight();

	//Set up the main camera
	MainCam = new Camera(0,0, screenWidth, screenHeight, m_pFramework);

}

void Game::Update(float delta)
{

	for (GameObject* go : m_GameObjects)
	{
		go->Update(delta);
	}

	CheckCollision();
}

void Game::Draw()
{
    glClearColor(0.2f, 0.3f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    ////Bind Texture 1
    //glActiveTexture(GL_TEXTURE1);
    //glBindTexture(GL_TEXTURE_2D, m_TextureID1);
    //GLint locSampler1 = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_Texture1");
    //glUniform1i(locSampler1, m_TextureID1);
    //
    //glActiveTexture(GL_TEXTURE2);
    //glBindTexture(GL_TEXTURE_2D, m_TextureID2);
    //GLint locSampler2 = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_Texture2");
    //glUniform1i(locSampler2, m_TextureID2);

    DrawScene(MainCam);
}

void Game::DrawScene(Camera* cam)
{
	for (GameObject* GO : m_GameObjects)
	{
		GO->Draw(m_pShaderProgram, cam);
	}
}

void Game::CheckCollision()
{
	for (GameObject* go : m_GameObjects)
	{
       
	}
}

bool Game::CheckObjectRadius(GameObject* p, GameObject* o)
{
	//Get player and other radius
	float pr = p->GetRadius();
	float or = o->GetRadius();

	//Getplayer and other position
	fw::Vec2 pp = p->GetPosition();
	fw::Vec2 op = o->GetPosition();

	float distanceSquared = (op.x - pp.x) * (op.x - pp.x) + (op.y - pp.y) * (op.y - pp.y);
	float radii = (pr + or) * (pr + or);

	if (distanceSquared <= radii)
		return true;

	return false;

}

void Game::OnEvent(fw::Event* e)
{

}