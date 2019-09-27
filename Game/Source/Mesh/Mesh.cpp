#include "Mesh.h"

Mesh::Mesh(VertexFormat* vertexFormat, uint num_vertices)
{
	for (uint v = 0; v < num_vertices; v++)
	{
        m_VertexFormats.push_back(vertexFormat[v]);
	}

    m_DrawNum = num_vertices;

    m_OffsetPosition = CDT::Vec2(0.0f,0.0f);

    int a = sizeof(m_VertexFormats[0]) * m_DrawNum;

	glGenBuffers(1, &m_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexFormat[0]) * m_DrawNum, m_VertexFormats.data(), GL_STATIC_DRAW);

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

	glDrawArrays(GL_LINE_LOOP, 0, m_DrawNum);
}

void Mesh::SetMeshWorldPosition(CDT::Vec2 pos)
{
    m_OffsetPosition = pos;
}
