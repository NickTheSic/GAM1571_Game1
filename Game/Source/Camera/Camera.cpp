#include "GamePCH.h"
#include "Camera.h"
#include "GameObject/GameObject.h"

Camera::Camera(const int x, const int y, const int width, const int height, fw::Framework* framework) :
	m_x{ x },
	m_y{y},
	m_Width{width},
	m_Height{height}
    {
		ReferenceObject = nullptr;

		//Get the size of the viewport
		//Then use the window size to get a more suitable scale
		float xSize = (float)framework->GetWindowWidth();
		float ySize = (float)framework->GetWindowHeight();
		fw::Vec2 scale = fw::Vec2(xSize, ySize);
		scale += fw::Vec2(xSize - width, ySize - height);
		ProjectionScale = scale;

		CameraPosition = fw::Vec2(0.f, 0.f);
    }

	void Camera::SetReferenceObject(GameObject* go)
	{
		ReferenceObject = go;
	}

	fw::Vec2 Camera::GetViewOffsetPosition()
	{
		fw::Vec2 pos = CameraPosition;
		if (ReferenceObject != nullptr)
			pos -= ReferenceObject->GetPosition();

		return pos;
	}

	void Camera::Draw(fw::ShaderProgram* sp)
	{
	}
