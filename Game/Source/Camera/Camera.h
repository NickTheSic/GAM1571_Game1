#pragma once

class GameObject;

    class Camera
    {
    public:
        Camera(int x, int y, int width, int height);

		void SetReferenceObject(GameObject* go);

		fw::Vec2 GetViewOffsetPosition();

		void Draw(fw::ShaderProgram* sp);

    protected:
		fw::Vec2 CameraPosition;
		GameObject* ReferenceObject;

		int m_x, m_y, m_Width, m_Height;

    private:
    };