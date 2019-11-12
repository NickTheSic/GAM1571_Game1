#include "GamePCH.h"
#include "GameObject/GameObject.h"

class AnInputController
{
public:
	AnInputController(GameObject* controlObj, fw::Framework* framework, float speed = 1)
	{
		ControllableObject = controlObj;
		m_pFramework = framework;
		m_Speed = speed;
	}

	void Update(float delta)
	{
		if (ControllableObject == nullptr)
			return;

		if (m_pFramework->IsKeyDown(VK_UP) || m_pFramework->IsKeyDown('W'))
			MoveUp(delta * m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_DOWN) || m_pFramework->IsKeyDown('S'))
			MoveUp(delta * -m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_LEFT) || m_pFramework->IsKeyDown('A'))
			MoveRight(delta * -m_Speed);
			
		if (m_pFramework->IsKeyDown(VK_RIGHT) || m_pFramework->IsKeyDown('D'))
			MoveRight(delta * m_Speed);



	}

private:

	void MoveRight(float value)
	{
		fw::Vec2 newPos = ControllableObject->GetPosition();
		newPos.x += value;
		//newPos.x = fw::Clamp<float>(newPos.x, -0, 1000);
		ControllableObject->SetPosition(newPos);
	}

	void MoveUp(float value)
	{
		fw::Vec2 newPos = ControllableObject->GetPosition();
		newPos.y += value;
		//newPos.y = fw::Clamp<float>(newPos.y, -0, 1000);
		ControllableObject->SetPosition(newPos);
	}

	float m_Speed;

	fw::Framework* m_pFramework;
	GameObject* ControllableObject;
};