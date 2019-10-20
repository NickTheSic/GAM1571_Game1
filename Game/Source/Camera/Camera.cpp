#include "GamePCH.h"
#include "Camera.h"
#include "GameObject/GameObject.h"

    Camera::Camera(int x, int y, int width, int height)
    {
		ReferenceObject = nullptr;
        glViewport(x, y, width, height);
    }

	Camera::Camera()
	{
		ReferenceObject = nullptr;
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
		GLuint program = sp->GetProgram();

		GLint ViewOffsetLoc = glGetUniformLocation(program, "u_ViewTranslation");
		glUniform2f(ViewOffsetLoc, GetViewOffsetPosition().x, GetViewOffsetPosition().y);

		glUseProgram(program);

	}
