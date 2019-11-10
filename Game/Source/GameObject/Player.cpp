#include "GamePCH.h"
#include "Player.h"
#include "GameObject.h"
#include "../AnInputController.h"

Player::Player(Mesh* mesh, GLuint textureid, float radius) : GameObject(mesh, textureid, radius)
{
	m_InputController = nullptr;
}

Player::~Player()
{
	SafeDelete(m_InputController);
}

void Player::Update(float delta)
{
	if (m_InputController != nullptr)
	{
		m_InputController;
	}
}

void Player::SetPlayerInputController(AnInputController* aic)
{
	m_InputController = aic;
}
