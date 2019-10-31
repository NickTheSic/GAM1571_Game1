#pragma once
#include <math.h>

namespace fw
{
	struct Vec2
	{
    public:
		float x, y;

        Vec2() :
            x(0.0f),
            y(0.0f)
        {}

		Vec2(float ax, float ay) :
			x (ax),
            y (ay)
            {}

        void Set(float ax, float ay)
        {
            x = ax;
            y = ay;
        }

        float CalculateDistance(const Vec2& v) //Get distance
        {
            float sqr = x * v.x + y * v.y;
            return sqrtf(sqr);
        }

        Vec2 operator+(const Vec2& v) const //Add a vector
        {
            return Vec2(x + v.x, y + v.y);
        }

        Vec2 operator *=(float s) //Multiply by a scalar
        {
            x *= s;
            y *= s;
            return *this;
        }

        Vec2 operator * (float s)
        {
            x = x* s;
            y = y* s;
            return *this;
        }

        Vec2 operator * (double s)
        {
            x = x * s;
            y = y * s;
            return *this;
        }

        Vec2 operator *= (Vec2 v)
        {
            x *= v.x;
            y *= v.y;
            return *this;
        }

        Vec2 operator+=(const Vec2& v)
        {
            x += v.x;
            y += v.y;
            return *this;
        }

		Vec2 operator-=(const Vec2& v)
		{
			x -= v.x;
			y -= v.y;
			return *this;
		}


        Vec2 operator=(const Vec2& v)
        {
            x = v.x;
            y = v.y;
            return *this;
        }
	};//End struct
}//End namespace