#pragma once
#include "FrameworkPCH.h"

//I want to make this a framework thing
namespace fw
{
    struct VertexFormat
    {
        Vec2 pos;
        Vec2 uv;
        Colour color;
         
        VertexFormat(float ax, float ay, uchar ar, uchar ag, uchar ab, uchar aa)
        {
            pos.x = ax;
            pos.y = ay;
            uv.x = ax;
            uv.y = ay;
            color.r = ar;
            color.g = ag;
            color.b = ab;
            color.a = aa;
        }

        VertexFormat(float ax, float ay, float au, float av, uchar ar, uchar ag, uchar ab, uchar aa)
        {
            pos.x = ax;
            pos.y = ay;
            uv.x = au;
            uv.y = av;
            color.r = ar;
            color.g = ag;
            color.b = ab;
            color.a = aa;
        }

        VertexFormat(const Vec2& apos, const Vec2& auv, const Colour& acol)
        {
            pos = apos;
            uv = auv;
            color = acol;
        }

        VertexFormat(const Vec2& apos, const Colour& acol)
        {
            pos = apos;
            uv = apos;
            color = acol;
        }

        Vec2 GetPos()
        {
            return pos;
        }

        Vec2 GetUV()
        {
            return uv;
        }

        Colour GetColor()
        {
            return color;
        }
    };
}