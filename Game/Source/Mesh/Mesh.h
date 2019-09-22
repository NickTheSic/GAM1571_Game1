#include <vector>
#include "../../Libraries/Framework/Source/FrameworkPCH.h"

class Vertex
{
public:
	Vertex(const fw::Vector2& positions);

	inline fw::Vector2 GetPos()
	{
		return m_vPositions;
	}

private:
	fw::Vector2 m_vPositions;
};

class Mesh
{
public:
	Mesh(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices, int meshNumber = 0);
	~Mesh();

	void Draw(fw::ShaderProgram* pShade = nullptr);
private:

	int m_MeshNumber;
	
	enum
	{
		POSITION_VB,

		INDEX_VB,
		NUM_BUFFERS,
	}; 
	
	GLuint m_VertexArrayObject;
	GLuint m_VertexArrayBuffer[NUM_BUFFERS];

	std::vector<fw::Vector2> m_Positions;
	std::vector<fw::Vector2> m_Indices;
};