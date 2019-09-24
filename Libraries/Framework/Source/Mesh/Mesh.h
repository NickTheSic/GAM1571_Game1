#pragma once

#include <vector>
#include "FrameworkPCH.h"


namespace fw
{
    class Vertex
    {
    public:
        Vertex(const Vector2& positions);

        inline Vector2 GetPos()
        {
            return m_vPositions;
        }

    private:
        fw::Vector2 m_vPositions;
    };//End vertex class

    class Mesh
    {
    public:
        Mesh(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices);
        ~Mesh();

        void Draw(fw::ShaderProgram* pShade = nullptr);
    private:

        enum
        {
            POSITION_VB,

            INDEX_VB,
            NUM_BUFFERS,
        };

        GLuint m_VertexArrayObject;
        GLuint m_VertexArrayBuffer[NUM_BUFFERS];

        std::vector<Vector2> m_Positions;
        std::vector<unsigned int> m_Indices;
    };//End mesh class
}//End Namespace