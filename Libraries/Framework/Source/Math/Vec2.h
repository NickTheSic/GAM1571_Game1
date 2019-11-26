#pragma once
#include <math.h>

namespace fw
{
    template<class TYPE>
	class TVec2
	{
    public:
        TYPE x, y;

        TVec2() :
            x(0),
            y(0)
        {}

        TVec2(TYPE ax, TYPE ay) :
			x (ax),
            y (ay)
            {}

        void Set(TYPE ax, TYPE ay)
        {
            x = ax;
            y = ay;
        }

        float CalculateDistance(const TVec2& v) //Get distance
        {
            float sqr = x * v.x + y * v.y;
            return sqrtf(sqr);
        }

        TVec2 operator+(const TVec2& v) const //Add a vector
        {
            return Vec2(x + v.x, y + v.y);
        }

        TVec2 operator *=(float s) //Multiply by a scalar
        {
            x *= s;
            y *= s;
            return *this;
        }

        TVec2 operator * (float s)
        {
            x = x* s;
            y = y* s;
            return *this;
        }

        TVec2 operator * (double s)
        {
            x = x * s;
            y = y * s;
            return *this;
        }

        TVec2 operator *= (TVec2 v)
        {
            x *= v.x;
            y *= v.y;
            return *this;
        }

        TVec2 operator+=(const TVec2& v)
        {
            x += v.x;
            y += v.y;
            return *this;
        }

        TVec2 operator-=(const TVec2& v)
		{
			x -= v.x;
			y -= v.y;
			return *this;
		}

        //TVec2 operator[](int i)
        //{
        //    return *this[i];
        //}

        TVec2 operator=(const TVec2& v)
        {
            x = v.x;
            y = v.y;
            return *this;
        }
	};//End struct


	typedef TVec2<float> Vec2;
	typedef TVec2<int> iVec2;


}//End namespace