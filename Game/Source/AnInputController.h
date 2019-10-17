#include "GamePCH.h"
#include "GameObject/GameObject.h"

class AnInputController
{
public:
	AnInputController(GameObject* player, fw::Framework* framework, float speed = 1)
	{
		ControllableObject = player;
		m_pFramework = framework;
		m_Speed = speed;
	}

	void Update(float delta)
	{
		if (ControllableObject == nullptr)
			return;

		if (m_pFramework->IsKeyDown(VK_UP))
			MoveUp(delta * m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_DOWN))
			MoveUp(delta * -m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_LEFT))			
			MoveRight(delta * -m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_RIGHT))
			MoveRight(delta * m_Speed);

	}



private:

	void MoveRight(float value)
	{
		fw::Vec2 newPos = ControllableObject->GetPosition();
		newPos.x += value;
		ControllableObject->SetPosition(newPos);
	}

	void MoveUp(float value)
	{
		fw::Vec2 newPos = ControllableObject->GetPosition();
		newPos.y += value;
		ControllableObject->SetPosition(newPos);
	}
	float m_Speed;

	fw::Framework* m_pFramework;
	GameObject* ControllableObject;
};