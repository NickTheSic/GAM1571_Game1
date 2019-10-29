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
            uv.x = (ax * 0.5f) + 1.f;
            uv.y = (ay * 0.5f) + 1.f;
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

        VertexFormat(const Vec2& apos, float au, float av, const Colour& acol)
        {
            pos = apos;
            uv.x = au;
            uv.y = av;
            color = acol;
        }

        VertexFormat(const Vec2& apos, const Colour& acol)
        {
            pos = apos;
            //uv = apos;
            float width = 1000;
            float height = 800;
            uv.x = (apos.x / width) + 0.5;
            uv.y = (apos.y / height) + 0.5;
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