#include "Mesh.h"

Mesh::Mesh(VertexFormat* vertexFormat, uint num_vertices)
{
	for (uint v = 0; v < num_vertices; v++)
	{
		//m_Positions.push_back(vertexFormat[v].GetPos());
		//m_Colours.push_back(vertexFormat[v].GetColor());
		m_VertexFormats.push_back(vertexFormat[v]);
	}

	glGenBuffers(1, &m_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexFormat) * num_vertices, &m_VertexFormats, GL_STATIC_DRAW);

}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &m_VBO);
}

void Mesh::Draw(fw::ShaderProgram* sp)
{

	if (sp == nullptr)
	{
		fw::OutputMessage("Shader Program was null");
		return;
	}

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

	glDrawArrays(GL_TRIANGLE_FAN, 0, m_VertexFormats.size());
}