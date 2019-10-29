
//I want to make this a framework thing
namespace fw
{
    struct VertexFormat
    {
        fw::Vec2 pos;
        fw::Colour color;

        VertexFormat(float ax, float ay, uchar ar, uchar ag, uchar ab, uchar aa)
        {
            pos.x = ax;
            pos.y = ay;
            color.r = ar;
            color.g = ag;
            color.b = ab;
            color.a = aa;
        }

        VertexFormat(const fw::Vec2& apos, const fw::Colour& acol)
        {
            pos = apos;
            color = acol;
        }

        fw::Vec2 GetPos()
        {
            return pos;
        }

        fw::Colour GetColor()
        {
            return color;
        }
    };
}