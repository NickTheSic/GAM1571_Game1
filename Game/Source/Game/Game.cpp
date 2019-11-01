#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameObject/GameObject.h"
#include "Camera/Camera.h"
#include "AnInputController.h"
#include "Sprites/Sprite.h"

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
    
    m_AngrySprite = nullptr;
    m_HappySprite = nullptr;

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
    SafeDelete(m_AngrySprite);
    SafeDelete(m_HappySprite);

	for (GameObject* go : m_GameObjects)
	{
		SafeDelete(go);
	}
}

void Game::Init()
{
    wglSwapInterval(0);

    //Load Texture
    m_TextureID1 = fw::LoadTexture("Data/Textures/Angry.png");
    m_TextureID2 = fw::LoadTexture("Data/Textures/Happy.png");

    m_AngrySprite = new Sprite(m_TextureID1);
    m_HappySprite = new Sprite(m_TextureID2);

	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

	//Set Up the enemy gameobject
	float TriangleRadius = 50.f;
	m_pTriangleMesh = new Mesh();
	m_pTriangleMesh->MakeTriangle(TriangleRadius, fw::Colour(0,0,255,255), 1.f);

	for (int i = 0; i < 5; i++)
	{
		m_GameObjects.push_back(AddEnemyObject());
	}

	//Setup the player gameobject
	float CircleRadius = 50.f;
	m_pCircleMesh = new Mesh();
	m_pCircleMesh->MakeCircle(CircleRadius, fw::Colour(255,0,0));
    m_pPlayer = new GameObject(m_pCircleMesh, CircleRadius * 0.75f);
	PlayerAIC = new AnInputController(m_pPlayer, m_pFramework, 700);
	m_pPlayer->SetInputController(PlayerAIC);
	m_pPlayer->SetType(GOType::Player);

	int screenWidth = m_pFramework->GetWindowWidth();
	int screenHeight = m_pFramework->GetWindowHeight();

	//Set up the main camera
	MainCam = new Camera(0,0, screenWidth, screenHeight, m_pFramework);
	MainCam->SetReferenceObject(m_pPlayer);

	m_GameObjects.push_back(m_pPlayer);

	//Set up the goal Object
	m_pSquareMesh = new Mesh();
	m_pSquareMesh->MakeSquare(50.f, fw::Colour(0, 255, 0));
	m_pGoal = new GameObject(m_pSquareMesh, 50.f);
	m_pGoal->SetType(GOType::Goal);

	m_GameObjects.push_back(m_pGoal);

	m_pBGMesh = new Mesh();
	m_pBGMesh->MakeSquare(1000, fw::Colour(0, 0, 0));
	m_Bg = new GameObject(m_pBGMesh);

	//This is to get the ratio of the minimap based off of the width I want it to be
	int minimapSizeX = 340;
	int minimapSizeY = (int)(((float)minimapSizeX / (float)screenWidth) * screenHeight);

	MiniMap = new Camera(0, 0, minimapSizeX, minimapSizeY, m_pFramework);
	MiniMap->SetReferenceObject(m_Bg);

	m_pMiniMapOutline = new Mesh();
	m_pMiniMapOutline->MakeSquare(1000.f);

	ResetLevel();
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

    //Bind Texture 1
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

	glLineWidth(0.1f);
	DrawScene(MiniMap);

	m_pMiniMapOutline->Draw(m_pShaderProgram, fw::Vec2(0.f,0.f), MiniMap, GL_LINE_LOOP);

    //m_AngrySprite->Draw(m_pShaderProgram, MainCam);

}

void Game::DrawScene(Camera* cam)
{
	m_Bg->Draw(m_pShaderProgram, cam); //So it draws behind everything else

	for (GameObject* GO : m_GameObjects)
	{
		GO->Draw(m_pShaderProgram, cam);
	}
}

void Game::NextLevel()
{
	m_GameObjects.push_back(AddEnemyObject());
	ResetLevel();
}

void Game::ResetLevel()
{
	fw::Vec2 player = fw::Vec2(-900.f, 900.f);
	fw::Vec2 goal = fw::Vec2(900.f, -900.f);
	for (GameObject* go : m_GameObjects)
	{
		if (go->GetGOType() == GOType::Player)
		{
			go->SetPosition(player);
			continue;
		}

		else if (go->GetGOType() == GOType::Goal)
		{
			go->SetPosition(goal);
			continue;
		}

		else if (go->GetGOType() == GOType::Enemy)
		{
			fw::Vec2 RandPos = fw::RandomVec2(-1000.f, 1000.f);
			go->SetPosition(RandPos);
		}

		else
		{
		
		}
	}
}

GameObject* Game::AddEnemyObject()
{
	GameObject* m_pEnem = new GameObject(m_pTriangleMesh, 50.f * 0.5f);
	fw::Vec2 Ranpos = fw::RandomVec2(-1, 1);
	m_pEnem->SetPosition(Ranpos);
	m_pEnem->SetType(GOType::Enemy);
	return m_pEnem;
}

void Game::CheckCollision()
{
	for (GameObject* go : m_GameObjects)
	{
		if (go->GetGOType() == GOType::Player)
			continue;

		else if (go->GetGOType() == GOType::Goal)
		{
			if (CheckObjectRadius(m_pPlayer, go))
			{
				NextLevel();
			}
		}

		else if (go->GetGOType() == GOType::Enemy)
		{
			if (CheckObjectRadius(m_pPlayer, go))
			{
				ResetLevel();
			}
		}

		else
		{

		}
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