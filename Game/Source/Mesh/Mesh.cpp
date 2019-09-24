#include "Mesh.h"

Vertex::Vertex(const fw::Vector2& positions)
{
	this->m_vPositions = positions;
}

Mesh::Mesh(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices, int meshNumber)
{
	m_MeshNumber = meshNumber;

	//I took all this code from a previous project
	glGenVertexArrays(1, &m_VertexArrayObject);
	glBindVertexArray(m_VertexArrayObject);

	m_Positions.reserve(numVertices);
	m_Indices.reserve(numIndices);

	for (int i = 0; i < numVertices; i++)
	{
		m_Positions.push_back(vertices[i].GetPos());
	}

	for (int i = 0; i < numIndices; i++)
	{
		m_Indices.push_back(indices[i]);
	}

	glGenBuffers(NUM_BUFFERS, &m_VertexArrayObject);
	glBindBuffer(GL_ARRAY_BUFFER, m_VertexArrayBuffer[POSITION_VB]);
	glBufferData(GL_ARRAY_BUFFER, numVertices * sizeof(m_Positions[0]), &m_Positions[0], GL_STATIC_DRAW);

	glEnableVertexAttribArray(m_MeshNumber);
	glVertexAttribPointer(m_MeshNumber, 2, GL_FLOAT, GL_FALSE, 0, 0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_VertexArrayBuffer[INDEX_VB]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(indices[0]), &indices[0], GL_STATIC_DRAW);

	glBindVertexArray(0);

}

Mesh::~Mesh()
{
	glDeleteVertexArrays(1, &m_VertexArrayObject);
}

void Mesh::Draw(fw::ShaderProgram* pShade)
{

	if (pShade != nullptr)
		glUseProgram(pShade->GetProgram());

	glBindVertexArray(m_VertexArrayObject);
	//glBindVertexArray(m_MeshNumber);

	glDrawElements(GL_TRIANGLES, m_Indices.size(), GL_UNSIGNED_INT, 0);

	glBindVertexArray(0);
}
