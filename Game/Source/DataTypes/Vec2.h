#pragma once

namespace CDT
{
	struct Vec2
	{
		float x, y;
		Vec2(float ax = 0.0f, float ay = 0.0f)
		{
			x = ax;
			y = ay;
		}

        inline Vec2 operator=(const Vec2& v)
        {
            x = v.x;
            y = v.y;
            return *this;
        }

	};//End struct
}//End namespace