#include "GamePCH.h"
#include "Mesh.h"

Mesh::Mesh(VertexFormat* vertexFormat, uint num_vertices, uint* indices, uint num_indices)
{
	for (uint v = 0; v < num_vertices; v++)
	{
        m_VertexFormats.push_back(vertexFormat[v]);
	}

    m_DrawNum = num_vertices;

    SetMeshWorldPosition(CDT::Vec2(0.0f,0.0f));
    SetGLDrawType(GL_TRIANGLE_FAN);

	glGenBuffers(1, &m_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexFormat[0]) * m_DrawNum, m_VertexFormats.data(), GL_STATIC_DRAW);
}

Mesh::Mesh(CDT::Vec2* vec, CDT::Colour col, uint num_vertexs)
{
    for (uint v = 0; v < num_vertexs; v++)
    {
        m_VertexFormats.push_back(VertexFormat(vec[v], col));
    }

    m_DrawNum = num_vertexs;

    SetMeshWorldPosition(CDT::Vec2(0.0f, 0.0f));
    SetGLDrawType(GL_TRIANGLE_FAN);

    glGenBuffers(1, &m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_VertexFormats[0]) * m_DrawNum, m_VertexFormats.data(), GL_STATIC_DRAW);
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &m_VBO);
}

void Mesh::Draw(fw::ShaderProgram* sp)
{

	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    GLint loc = glGetAttribLocation(sp->GetProgram(), "a_Position");
    glEnableVertexAttribArray(loc);
    glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 12, (void*)0);

    GLint locCol = glGetAttribLocation(sp->GetProgram(), "a_Color");
    if (locCol != -1)
    {
        glEnableVertexAttribArray(locCol);
        glVertexAttribPointer(locCol, 4, GL_UNSIGNED_BYTE, GL_TRUE, 12, (void*)8);
    }

    GLint PosOffsetLoc = glGetUniformLocation(sp->GetProgram(), "u_Position");
    glUniform2f(PosOffsetLoc, m_OffsetPosition.x, m_OffsetPosition.y);

	glUseProgram(sp->GetProgram());

	glDrawArrays(m_GL_DRAW_TYPE, 0, m_DrawNum);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::SetMeshWorldPosition(CDT::Vec2 pos)
{
    m_OffsetPosition = pos;
}

void Mesh::SetGLDrawType(int glType)
{
    m_GL_DRAW_TYPE = glType;
}
