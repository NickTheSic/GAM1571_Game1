#pragma once

typedef unsigned char uchar;

namespace CDT
{
	struct Colour
	{
		uchar r, g, b, a;
		Colour(uchar ar = 1, uchar ag = 1, uchar ab = 1, uchar aa = 1)
		{
			r = ar;
			g = ag;
			b = ab;
			a = aa;
		}
	};//End struct
} //End namespace