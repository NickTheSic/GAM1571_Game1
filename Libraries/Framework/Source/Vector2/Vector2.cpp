#include "Vector2.h"

namespace fw
{
	Vector2::Vector2(float aX, float aY)	:
		x (aX),
		y (aY)
	{

	}

    Vector2::Vector2()
        : x(0)
        , y(0)
    {

    }

    Vector2::Vector2(const Vector2& v)
        : x(v.x)
        , y(v.y)
    {

    }

    Vector2 Vector2::operator=(const Vector2& v)
    {
        x = v.x;
        y = v.y;

        return *this;
    }
}//end of namspace
