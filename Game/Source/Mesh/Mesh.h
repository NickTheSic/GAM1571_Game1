#pragma once
#include "GamePCH.h"

class Mesh
{
public:
	Mesh();
	virtual ~Mesh();

    void Init(fw::VertexFormat* vertexFormat, uint num_vertices);
    void Init(fw::Vec2* vec, fw::Colour col, uint num_vertexs);
    void Init(fw::VertexFormat* vertexFormat, uint num_vertices, uint8* indices, uint8 num_indices);

	void Draw(fw::ShaderProgram* sp, fw::Vec2 offsetPosition, class Camera* cam, int aglDrawType = GL_TRIANGLE_FAN);

    void MakeCircle(float radius = 1, fw::Colour col = fw::Colour());
	void MakeTriangle(float scale = 1, fw::Colour col = fw::Colour(), float divisable = 2.0f);
	void MakeSquare( float scale = 1, fw::Colour col = fw::Colour());

private:
	GLuint m_VBO;
    GLuint m_IBO;

    int m_Vertices;
    int m_Indices;
};
