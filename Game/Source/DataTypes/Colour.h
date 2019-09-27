#pragma once

typedef unsigned char uchar;

namespace CDT
{
	struct Colour
	{
		uchar r, g, b, a;
		Colour(uchar ar = 255, uchar ag = 255, uchar ab = 255, uchar aa = 255)
		{
			r = ar;
			g = ag;
			b = ab;
			a = aa;
		}
	};//End struct
} //End namespace