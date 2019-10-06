#pragma once
#include "GamePCH.h"

typedef unsigned char uchar;
typedef unsigned int uint;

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

class Mesh
{
public:
	Mesh(VertexFormat* vertexFormat, uint num_vertices, uint* indices= nullptr, uint num_indices = 0);
    Mesh(fw::Vec2* vec,fw::Colour col, uint num_vertexs);
	virtual ~Mesh();

	void Draw(fw::ShaderProgram* sp, fw::Vec2 offsetPosition, int aglDrawType = GL_TRIANGLES);

private:
	GLuint m_VBO;
    int m_DrawNum;

};
