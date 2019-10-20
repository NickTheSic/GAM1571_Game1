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
	m_Bg = nullptr;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
    //SafeDelete(m_pPlayer);
	SafeDelete(m_pTriangleMesh);
	SafeDelete(m_pSquareMesh);
	//SafeDelete(m_pGoal);
	SafeDelete(m_pCircleMesh);
	SafeDelete(PlayerAIC);
	//SafeDelete(m_pEnemy);
	SafeDelete(m_pShaderProgram);

	for (GameObject* go : m_GameObjects)
	{
		SafeDelete(go);
	}
}

void Game::Init()
{
	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	//Set Up the enemy gameobject
	float TriangleRadius = 0.4f;
	m_pTriangleMesh = new Mesh();
	m_pTriangleMesh->MakeTriangle(TriangleRadius, fw::Colour(0,0,255,255), 3.f);

	for (int i = 0; i < 5; i++)
	{
		m_GameObjects.push_back(AddEnemyObject());
	}

	//Setup the player gameobject
	float CircleRadius = 0.1f;
	m_pCircleMesh = new Mesh();
	m_pCircleMesh->MakeCircle(CircleRadius, fw::Colour(255,0,0));
    m_pPlayer = new GameObject(m_pCircleMesh, CircleRadius * 0.75f);
	PlayerAIC = new AnInputController(m_pPlayer, m_pFramework, 2);
	m_pPlayer->SetInputController(PlayerAIC);

	m_GameObjects.push_back(m_pPlayer);

	//Set up the goal Object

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
	for (GameObject* GO : m_GameObjects)
	{
		GO->Draw(m_pShaderProgram);
	}
}

GameObject* Game::AddEnemyObject()
{
	GameObject* m_pEnem = new GameObject(m_pTriangleMesh, 0.4f * 0.25f);
	float x = rand() % 3;
	float y = rand() % 3;
	fw::Vec2 Ranpos = fw::Vec2(x, y);
	m_pEnem->SetPosition(Ranpos);
	return m_pEnem;
}

void Game::OnEvent(fw::Event* e)
{

}