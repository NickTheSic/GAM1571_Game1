#pragma once

struct fw::Vec2;
class GameObject;

    class Camera
    {
    public:
        Camera(int x, int y, int width, int height);

		void SetReferenceObject(GameObject* go);

    protected:
		fw::Vec2 CameraPosition;
		GameObject* ReferenceObject;

    private:
    };