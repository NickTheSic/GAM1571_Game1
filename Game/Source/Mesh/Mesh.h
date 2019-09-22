#include <vector>
#include "../../Libraries/Framework/Source/FrameworkPCH.h"

class Vertex
{

};

class Mesh
{
public:
	Mesh();
	~Mesh();

private:
	static int MESH_NUMBER;
	int m_VBO;

	std::vector<fw::Vector2> m_Positions;
};