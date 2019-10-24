#pragma once

class GameObject;

    class Camera
    {
    public:
		Camera(int x, int y, int width, int height, fw::Framework* framework);

		void SetReferenceObject(GameObject* go);

		fw::Vec2 GetViewOffsetPosition();

		void Draw(fw::ShaderProgram* sp); //Probably not needed anymore

    //protected:  Since I am lazy with my get and set functions right now
		//I WILL chnage this back later, I just want to see it work
		fw::Vec2 CameraPosition;
		GameObject* ReferenceObject;

		const int m_x, m_y, m_Width, m_Height;
		fw::Vec2 ProjectionScale;

    private:
    };