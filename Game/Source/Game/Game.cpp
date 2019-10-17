#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameObject/GameObject.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;

	m_TriangleMesh = nullptr;
	m_CircleMesh = nullptr;
    m_pPlayer = nullptr;
	m_pEnemy = nullptr;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
    SafeDelete(m_pPlayer);
	SafeDelete(m_TriangleMesh);
	SafeDelete(m_CircleMesh);
	SafeDelete(m_pEnemy);
	SafeDelete(m_pShaderProgram);
}

void Game::Init()
{
	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	m_TriangleMesh = new Mesh();
	m_TriangleMesh->MakeTriangle();


	m_CircleMesh->MakeCircle();
    m_pPlayer = new GameObject(m_CircleMesh);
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

    m_pPlayer->Update(delta);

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
    m_pPlayer->Draw(m_pShaderProgram);
}

void Game::OnEvent(fw::Event* e)
{

}