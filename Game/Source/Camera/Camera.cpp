#include "GamePCH.h"
#include "Camera.h"
#include "GameObject/GameObject.h"

    Camera::Camera(int x, int y, int width, int height)
    {
		ReferenceObject = nullptr;
		m_x = x;
		m_y = y;
		m_Height = height;
		m_Width = width;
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
		glViewport(m_x, m_y, m_Width, m_Height);
		GLuint program = sp->GetProgram();

		GLint ViewOffsetLoc = glGetUniformLocation(program, "u_ViewTranslation");
		glUniform2f(ViewOffsetLoc, GetViewOffsetPosition().x, GetViewOffsetPosition().y);

		GLint ScaleOffset = glGetUniformLocation(program, "u_ProjectionScale");
		glUniform2f(ScaleOffset, m_Width, m_Height);

		glUseProgram(program);

	}
