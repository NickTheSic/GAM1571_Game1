#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameSpecificObjects/GAMEOBJECTTEST.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;

    m_pPlayer = nullptr;
    m_pGrass = nullptr;
    m_pStar = nullptr;

    m_xPos = 0.0f;
    m_yPos = 0.0f;

}

Game::~Game()
{
    SafeDelete(m_pStar);
    SafeDelete(m_pGrass);
    SafeDelete(m_pPlayer);
	SafeDelete(m_pShaderProgram);
}

void Game::Init()
{
	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

    m_pPlayer = new Player();
    m_pGrass = new Grass();
    m_pStar = new Star();

    m_Circle = nullptr;
    //m_Circle = new Mesh();
    //m_Circle->MakeCircle();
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
    m_pGrass->Draw(m_pShaderProgram);
}

void Game::OnEvent(fw::Event* e)
{

}