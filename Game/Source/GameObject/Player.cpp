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

	fw::Vec2 pos = GetPosition();
	CollisionPoints[0]->SetPosition(pos);
	CollisionPoints[1]->SetPosition(pos.x + GetScale().x, pos.y);
	CollisionPoints[2]->SetPosition(pos.x, pos.y + GetScale().y / 1.2);
	CollisionPoints[3]->SetPosition(pos.x + GetScale().x, pos.y + GetScale().y / 1.2);

}

void Player::SetPlayerInputController(AnInputController* aic)
{
	m_InputController = aic;
}

void Player::CheckTilemap(Tile* objects, int numobjects)
{
	for (int obj = 0; obj < numobjects; obj++)
	{
		Tile* tile = &objects[obj];
		if ((tile->GetData()->Flags & 1) == 1) //If the flags and 1 = 1 then it is walkable and skip it
			continue;

		int tilex = tile->GetPosition().x / tile->GetScale().x;
		int tiley = tile->GetPosition().y / tile->GetScale().y;
		
		int tileindex = tiley * MAP_WIDTH + tilex;

		for (GameObject* go : CollisionPoints)
		{
			int gox = go->GetPosition().x / tile->GetScale().x;
			int goy = go->GetPosition().y / tile->GetScale().y;

			int goindex = goy * MAP_WIDTH + gox;

			if (goindex == tileindex)
				int b = 0;

		}
	}
}
