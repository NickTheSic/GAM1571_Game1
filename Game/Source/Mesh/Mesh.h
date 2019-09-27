#pragma once

#include <vector>
#include "../../Libraries/Framework/Source/FrameworkPCH.h"
#include "../DataTypes/Colour.h"
#include "../DataTypes/Vec2.h"

typedef unsigned char uchar;
typedef unsigned int uint;

struct VertexFormat
{
	//float x, y;
	//unsigned char r, g, b, a;

	CDT::Vec2 pos;
	CDT::Colour color;

	VertexFormat(float ax, float ay, uchar ar, uchar ag, uchar ab, uchar aa)
	{
		pos.x = ax;
		pos.y = ay;
		color.r = ar;
		color.g = ag;
		color.b = ab;
		color.a = aa;
	}

	VertexFormat(const CDT::Vec2& apos, const CDT::Colour& acol)
	{
		pos = apos;
		color = acol;
	}

	CDT::Vec2 GetPos()
	{
		return pos;
	}

	CDT::Colour GetColor()
	{
		return color;
	}

};

class Mesh
{
public:
	Mesh(VertexFormat* vertexFormat, uint num_vertices, uint* indices= nullptr, uint num_indices = 0);
	virtual ~Mesh();

	void Draw(fw::ShaderProgram* sp = nullptr);

    void SetMeshWorldPosition(CDT::Vec2 pos);

    //I set this up so I can draw different objects in a different way
    //Pass in a GL draw type and hopefully it works
    void SetGLDrawType(int glType);

private:
	GLuint m_VBO;

	std::vector<VertexFormat> m_VertexFormats;
    int m_DrawNum;

    CDT::Vec2 m_OffsetPosition;

    int m_GL_DRAW_TYPE; //

};
