#include "GamePCH.h"
#include "Game.h"
#include "../Mesh/Mesh.h"
#include "GameObject/GameObject.h"
#include "Camera/Camera.h"
#include "AnInputController.h"
#include "GameObject/Player.h"
#include "TileMapping/Map.h"

Game::Game(fw::Framework* fw) : GameCore(fw)
{
    m_pShaderProgram = nullptr;
    m_Mesh = nullptr;
	for (int i = 0; i < TileType::NUMTYPES; i++)
	{
		m_TileData[i] = nullptr;
	}
}

Game::~Game()
{
	SafeDelete(m_pShaderProgram);
	SafeDelete(MainCam);
    SafeDelete(m_Mesh);
    SafeDelete(m_Map);

	for (int i = 0; i < TileType::NUMTYPES; i++)
	{
		SafeDelete(m_TileData[i]);
	}

	for (GameObject* go : m_GameObjects)
	{
		SafeDelete(go);
	}
}

void Game::Init()
{
    wglSwapInterval(0);

    //Load Textures		//These are just the 2 types I had already for now
    TextureData[0] = fw::LoadTexture("Data/Textures/Empty.png");
	TextureData[1] = fw::LoadTexture("Data/Textures/Rock.png");
	TextureData[2] = fw::LoadTexture("Data/Textures/Tree.png");
	TextureData[3] = fw::LoadTexture("Data/Textures/Water.png");
	TextureData[4] = fw::LoadTexture("Data/Textures/Bridge.png");

	m_pShaderProgram = new fw::ShaderProgram("Data/Shaders/basic.vert", "Data/Shaders/basic.frag");

    m_Map = new Map("Data/JSON/map.json");

	int screenWidth = m_pFramework->GetWindowWidth();
	int screenHeight = m_pFramework->GetWindowHeight();

	//Set up the main camera
	MainCam = new Camera(0, 0, screenWidth, screenHeight, m_pFramework);

    m_Mesh = new Mesh();
    m_Mesh->MakeSquare();

	m_TileData[0] = new TileData(m_Mesh, TextureData[0], TileType::Empty, true);
	m_TileData[1] = new TileData(m_Mesh, TextureData[1], TileType::Rock, false);
	m_TileData[2] = new TileData(m_Mesh, TextureData[2], TileType::Tree, false);
	m_TileData[3] = new TileData(m_Mesh, TextureData[3], TileType::Water, false);
	m_TileData[4] = new TileData(m_Mesh, TextureData[4], TileType::Bridge, true);

    fw::Vec2 PlayerStart;

	float TILE_SIZE = 168;
	//for (int y = MAP_HEIGHT - 1; y >= 0; y--)
	for (int y = 0; y < MAP_HEIGHT; y++)
	{
		for (int x = 0; x < MAP_WIDTH; x++)
		{
			int INDEX = ((MAP_HEIGHT- 1 - y) * MAP_WIDTH + x); //I Feel like this is a little bit of a hack
			//GLuint TEXTURE = LEVEL_1[INDEX] + 1;

           if (LEVEL_1[INDEX] == 9) //NOTICE:  Assuming I leave the player as 9
           {
               LEVEL_1[INDEX] = 0;
               PlayerStart = fw::Vec2(x + 0.2f, y + 0.2f);
           }

			Tile* tile = new Tile(m_TileData[LEVEL_1[INDEX]]);
			tile->SetScale(TILE_SIZE, TILE_SIZE);
			tile->SetPosition(TILE_SIZE * x, TILE_SIZE * y);
			m_GameObjects.push_back(tile);
			m_Tiles.push_back(tile);
		}
	}

	PlayerTexture = fw::LoadTexture("Data/Textures/Link.png");
	Player* player = new Player(m_Mesh, PlayerTexture);
	AnInputController* controller = new AnInputController(player, m_pFramework, 300.f);
	player->SetPlayerInputController(controller);
	player->SetScale(140, 140);
	player->SetPosition(PlayerStart.x * TILE_SIZE, PlayerStart.y * TILE_SIZE);
	player->SetColliderPointsPositions();
	playerLocationIndex = m_GameObjects.size(); //Gets the amount of objects in the vector to get the proper index when I add it in the next line
	m_GameObjects.push_back(player);
    p = (Player*)m_GameObjects[playerLocationIndex];
}

void Game::Update(float delta)
{
	for (GameObject* go : m_Tiles)
	{
		go->Update(delta);
	}
    fw::Vec2 playerCurPos = p->GetPosition();
    p->Update(delta);

    if (p->CheckTilemap(m_Tiles.data(), m_Tiles.size()))
    {
        p->SetPosition(playerCurPos);
        p->SetColliderPointsPositions();
    }

}

void Game::Draw()
{
    glClearColor(0.2f, 0.3f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);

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

	GLint worldOffsetLoc = glGetUniformLocation(m_pShaderProgram->GetProgram(), "u_WorldTranslation");
	glUniform2f(worldOffsetLoc, m_pFramework->GetWindowWidth(), m_pFramework->GetWindowHeight());

    DrawScene(MainCam);
}

void Game::DrawScene(Camera* cam)
{
	for (GameObject* GO : m_GameObjects)
	{
		GO->Draw(m_pShaderProgram, cam);
	}
	//for (GameObject* GO : m_Tiles)
	//{
	//	//GO->Draw(m_pShaderProgram, cam);
	//}
	//m_GameObjects[playerLocationIndex]->Draw(m_pShaderProgram, cam);
}

void Game::CheckCollision()
{
	//for (GameObject* go : m_GameObjects)
	//{
	//	if (go->GetType() == GameObjectTypes::player)
	//	{
	//		//Player* p = (Player*)go;
	//		//p->CheckTilemap(m_Tiles[0],m_Tiles.size());
	//    }
	//}

	//Player* p = (Player*)m_GameObjects[playerLocationIndex];// ->CheckTilemap(m_Tiles[0], m_Tiles.size());
	//p->CheckTilemap(m_Tiles.data(), m_Tiles.size());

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