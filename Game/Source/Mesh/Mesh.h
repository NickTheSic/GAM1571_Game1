#pragma once
#include "GamePCH.h"

//struct VertexFormat
//{
//	fw::Vec2 pos;
//	fw::Colour color;
//
//	VertexFormat(float ax, float ay, uchar ar, uchar ag, uchar ab, uchar aa)
//	{
//		pos.x = ax;
//		pos.y = ay;
//		color.r = ar;
//		color.g = ag;
//		color.b = ab;
//		color.a = aa;
//	}
//
//	VertexFormat(const fw::Vec2& apos, const fw::Colour& acol)
//	{
//		pos = apos;
//		color = acol;
//	}
//
//	fw::Vec2 GetPos()
//	{
//		return pos;
//	}
//
//	fw::Colour GetColor()
//	{
//		return color;
//	}
//};

class Mesh
{
public:
	Mesh();
	virtual ~Mesh();

    void Init(fw::VertexFormat* vertexFormat, uint num_vertices);
    void Init(fw::Vec2* vec, fw::Colour col, uint num_vertexs);

	void Draw(fw::ShaderProgram* sp, fw::Vec2 offsetPosition, class Camera* cam, int aglDrawType = GL_TRIANGLE_FAN);

    void MakeCircle(float radius = 1, fw::Colour col = fw::Colour());
	void MakeTriangle(float scale = 1, fw::Colour col = fw::Colour(), float divisable = 2.0f);
	void MakeSquare( float scale = 1, fw::Colour col = fw::Colour());

private:
	GLuint m_VBO;
    int m_DrawNum;

};
