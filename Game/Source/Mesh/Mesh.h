#pragma once
#include "GamePCH.h"

typedef unsigned char uchar;
typedef unsigned int uint;

struct VertexFormat
{
	//float x, y;
	//unsigned char r, g, b, a;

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

	void Draw(fw::ShaderProgram* sp = nullptr);

    void SetMeshWorldPosition(fw::Vec2 pos);

    //I set this up so I can draw different objects in a different way
    //Pass in a GL draw type and hopefully it works
    void SetGLDrawType(int glType);

private:
	GLuint m_VBO;

	std::vector<VertexFormat> m_VertexFormats;
    int m_DrawNum;

    fw::Vec2 m_OffsetPosition;

    int m_GL_DRAW_TYPE; //

};
