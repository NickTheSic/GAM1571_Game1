#pragma once

namespace fw
{
    class GameObject
    {
    public:
    protected:
        Vec2 m_Position;
        Vec2 m_Size; //Keeps the width and height of the object
        float m_Radius; //For the 2D collision detection
    private:
        static int NumberOfGameObjects;
    };
}