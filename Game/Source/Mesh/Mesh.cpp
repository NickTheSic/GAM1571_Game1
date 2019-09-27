#include "Mesh.h"

Mesh::Mesh(VertexFormat* vertexFormat, uint num_vertices)
{
	for (uint v = 0; v < num_vertices; v++)
	{
        //CDT::Vec2 pos = vertexFormat[v].GetPos();
        //CDT::Colour col = vertexFormat[v].GetColor();
		//m_Positions.push_back(vertexFormat[v].GetPos());
		//m_Colours.push_back(vertexFormat[v].GetColor());
		//m_VertexFormats.push_back(VertexFormat(pos,col));
        m_VertexFormats.push_back(vertexFormat[v]);
	}

    m_DrawNum = num_vertices;

    int a = sizeof(m_VertexFormats[0]) * m_DrawNum;

	glGenBuffers(1, &m_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	//glBufferData(GL_ARRAY_BUFFER, sizeof(m_VertexFormats[0]) * m_DrawNum, &m_VertexFormats, GL_STATIC_DRAW);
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

	glUseProgram(sp->GetProgram());

	glDrawArrays(GL_LINE_LOOP, 0, m_DrawNum);
}