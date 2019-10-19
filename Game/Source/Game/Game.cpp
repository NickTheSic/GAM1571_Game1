#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameObject/GameObject.h"
#include "AnInputController.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;

	m_pTriangleMesh = nullptr;
	m_pCircleMesh = nullptr;
	m_pSquareMesh = nullptr;
	m_pGoal = nullptr;
    m_pPlayer = nullptr;
	m_pEnemy = nullptr;
	PlayerAIC = nullptr;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
    SafeDelete(m_pPlayer);
	SafeDelete(m_pTriangleMesh);
	SafeDelete(m_pSquareMesh);
	SafeDelete(m_pGoal);
	SafeDelete(m_pCircleMesh);
	SafeDelete(PlayerAIC);
	SafeDelete(m_pEnemy);
	SafeDelete(m_pShaderProgram);
}

void Game::Init()
{
	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	//Set Up the enemy gameobject
	m_pTriangleMesh = new Mesh();
	m_pTriangleMesh->MakeTriangle(0.3f, fw::Colour(0,0,255,255));
	m_pEnemy = new GameObject(m_pTriangleMesh);

	PlayerAIC = new AnInputController(m_pEnemy, m_pFramework, 2);
	m_pEnemy->SetInputController(PlayerAIC);

	m_GameObjects.push_back(m_pEnemy);

	//Setup the player gameobject
	m_pCircleMesh = new Mesh();
	m_pCircleMesh->MakeCircle(16, 0.4f, fw::Colour(0,255,0));
    m_pPlayer = new GameObject(m_pCircleMesh);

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

	//for (int i = 0; i < m_GameObjects.size(); i++)
	for (GameObject* go : m_GameObjects)
	{
		go->Update(delta);
	}

    //m_pPlayer->Update(delta);
	/*if (m_pFramework->IsKeyDown(VK_UP))
		m_yPos -= SPEED * delta;
	if (m_pFramework->IsKeyDown(VK_DOWN))
		m_yPos += SPEED * delta;
	if (m_pFramework->IsKeyDown(VK_LEFT))
		m_xPos += SPEED * delta;
	if (m_pFramework->IsKeyDown(VK_RIGHT))
		m_xPos -= SPEED * delta;*/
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
    m_pPlayer->Draw(m_pShaderProgram);

	m_pEnemy->Draw(m_pShaderProgram);
}

void Game::OnEvent(fw::Event* e)
{

}