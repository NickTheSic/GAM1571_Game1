#pragma once

namespace fw
{
	struct Vec2
	{
    public:
		float x, y;

        Vec2() { x = 0.0f, y = 0.0f; }

		Vec2(float ax, float ay)
		{
			x = ax;
			y = ay;
		}

        void Set(float ax, float ay)
        {
            x = ax;
            y = ay;
        }

        float CalculateDistance(const Vec2& v)
        {
            float sqrt = x * v.x + y * v.y;
            return sqrt;
        }

        Vec2 operator+(const Vec2& v) const
        {
            return Vec2(x + v.x, y + v.y);
        }

        Vec2 operator *=(float s)
        {
            x *= s;
            y *= s;
            return *this;
        }

        Vec2 operator+=(const Vec2& v)
        {
            x += v.x;
            y += v.y;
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