#include "GamePCH.h"

class AABB
{
public:

    //bool IsOverlapping(AABB* other);

protected:
    fw::Vec2 m_Min;
    fw::Vec2 m_Max;

   // AABB operator +(fw::Vec2 o)
   // {
   //     m_Min + o;
   //     m_Max + o;
   // }

private:

};
/*
Game Is collliding {
    Gamobject is colliding with other object
}   

Gameobject is collidiong(other obj)
{
    GetWorlAABB is collidiong other GetWorldAABB
}

Getworld AABB()
{
position + AABB
}
*/
