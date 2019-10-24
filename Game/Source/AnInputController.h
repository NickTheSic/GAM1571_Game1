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
		newPos.x = Clampf(newPos.x, -1000, 1000);
		ControllableObject->SetPosition(newPos);
	}

	void MoveUp(float value)
	{
		fw::Vec2 newPos = ControllableObject->GetPosition();
		newPos.y += value;
		newPos.y = Clampf(newPos.y, -1000, 1000);
		ControllableObject->SetPosition(newPos);
	}

	float Clampf(float val, float min, float max)
	{
		if (val < min)
			return min;

		if (val > max)
			return max;

		return val;
	}

	float m_Speed;

	fw::Framework* m_pFramework;
	GameObject* ControllableObject;
};