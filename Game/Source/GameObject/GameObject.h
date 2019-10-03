#pragma once

class Vec2;
    class GameObject
    {
    public:
		GameObject();
    protected:
        fw::Vec2 m_Position;
        fw::Vec2 m_Size; //Keeps the width and height of the object
        float m_Radius; //For the 2D collision detection
    private:
        static int NumberOfGameObjects;
    };