#include "GamePCH.h"
#include "Player.h"
#include "GameObject.h"
#include "../AnInputController.h"
#include "TileMapping/Tile.h"
#include "TileMapping/Map.h"


Player::Player(Mesh* mesh, GLuint textureid, float radius) : GameObject(mesh, textureid, radius)
{
	m_InputController = nullptr;

	GameObject* bottomLeft = new GameObject(nullptr, 0, 1);
	GameObject* bottomRight = new GameObject(nullptr, 0, 1);
	GameObject* topLeft = new GameObject(nullptr, 0, 1);
	GameObject* topRight = new GameObject(nullptr, 0, 1);

	CollisionPoints.push_back(bottomLeft);
	CollisionPoints.push_back(bottomRight);
	CollisionPoints.push_back(topLeft);
	CollisionPoints.push_back(topRight);

	Type = GameObjectTypes::player;
	SetColliderPointsPositions();
}

Player::~Player()
{
	SafeDelete(m_InputController);

	for (GameObject* go : CollisionPoints)
	{
		SafeDelete(go);
	}
}

void Player::Update(float delta)
{

	if (m_InputController != nullptr)
	{
		m_InputController->Update(delta);
	}

	SetColliderPointsPositions();
}

void Player::SetColliderPointsPositions()
{
	fw::Vec2 pos = GetPosition();
	CollisionPoints[0]->SetPosition(pos);
	CollisionPoints[1]->SetPosition(pos.x + GetScale().x, pos.y);
	CollisionPoints[2]->SetPosition(pos.x, pos.y + GetScale().y / 1.6);
	CollisionPoints[3]->SetPosition(pos.x + GetScale().x, pos.y + GetScale().y / 1.6);
}

void Player::SetPlayerInputController(AnInputController* aic)
{
	m_InputController = aic;
}

bool Player::CheckTilemap(Tile** objects, int numobjects)
{
	//return false; //This doesn't work properly yet.  It moves it to the wrong positions
	//This gets stuck a top colision

	for (int obj = 0; obj < numobjects; obj++)
	{

		if (objects[obj]->GetData() == nullptr) //GetDataCheck
			continue;

		if ((objects[obj]->GetData()->Flags & 1) == 1) //If the flags and 1 = 1 then it is walkable and skip it
			continue;

		int tilex = objects[obj]->GetPosition().x / objects[obj]->GetScale().x;
		int tiley = objects[obj]->GetPosition().y / objects[obj]->GetScale().y;
		
		int tileindex = tiley * MAP_WIDTH + tilex;

		for (GameObject* go : CollisionPoints)
		{
			fw::Vec2 gopos = go->GetPosition();

			int gox = gopos.x / objects[obj]->GetScale().x;
			int goy = gopos.y / objects[obj]->GetScale().y;

			int goindex = goy * MAP_WIDTH + gox;

			if (goindex == tileindex)
			{
				//Tile* tile = objects[obj];
                //
				//float xmove = 0;
                //
				//if (gopos.x < tile->GetPosition().x + tile->GetScale().x / 2)
				//	xmove = tile->GetPosition().x - gopos.x;
                //
				//if (gopos.x > tile->GetPosition().x + tile->GetScale().x / 2)
				//	xmove = (tile->GetPosition().x + tile->GetScale().x) - gopos.x;
                //
				//float ymove = 0;
                //
				//if (gopos.y < tile->GetPosition().y + tile->GetScale().y / 2)
				//	ymove = tile->GetPosition().y - gopos.y;
                //
				//if (gopos.y > tile->GetPosition().y + tile->GetScale().y / 2)
				//	ymove = (tile->GetPosition().y + tile->GetScale().y) - gopos.y;
                //
				//SetPosition(GetPosition().x + xmove, GetPosition().y + ymove);
				//fw::Vec2 apos = GetPosition();
				//SetColliderPointsPositions();
				//int b = 0;

				return true;
			}
		}
	}
	return false;
}
