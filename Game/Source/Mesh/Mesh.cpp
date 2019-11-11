#include "GamePCH.h"
#include "Mesh.h"
#include "Camera/Camera.h"

Mesh::Mesh()
{
    m_Vertices = 0;
    m_Indices = 0;
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_IBO);
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &m_VBO);
    glDeleteBuffers(1, &m_IBO);
}

void Mesh::Init(fw::VertexFormat* vertexFormat, uint num_vertices)
{
    m_Vertices = num_vertices;

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexFormat[0]) * m_Vertices, vertexFormat, GL_STATIC_DRAW);
}

void Mesh::Init(fw::Vec2* vec, fw::Colour col, uint num_vertexs)
{
    m_Vertices = num_vertexs;

    std::vector<fw::VertexFormat> m_VertexFormats;
    for (uint v = 0; v < num_vertexs; v++)
    {
        m_VertexFormats.push_back(fw::VertexFormat(vec[v], col));
    }

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_VertexFormats[0]) * m_Vertices, m_VertexFormats.data(), GL_STATIC_DRAW);
}

void Mesh::Init(fw::VertexFormat* vertexFormat, uint num_vertices, uint8* indices, uint8 num_indices)
{
    m_Vertices = num_vertices;
    m_Indices = num_indices;

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexFormat[0]) * m_Vertices, vertexFormat, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, m_IBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(indices[0]) * num_indices, indices, GL_STATIC_DRAW);
}

void Mesh::Draw(fw::ShaderProgram* sp, fw::Vec2 offsetPoition, Camera* cam, int aglDrawType)
{

	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    float systime = (float)fw::GetSystemTime();
    GLuint program = sp->GetProgram();

	//This sets up the cameras view, at least what I had in my Camera Draw
	glViewport(cam->m_x, cam->m_y, cam->m_Width, cam->m_Height);

	GLint ViewOffsetLoc = glGetUniformLocation(program, "u_ViewTranslation");
	glUniform2f(ViewOffsetLoc, cam->GetViewOffsetPosition().x, cam->GetViewOffsetPosition().y);

	GLint ScaleOffset = glGetUniformLocation(program, "u_ProjectionScale");
	glUniform2f(ScaleOffset, cam->ProjectionScale.x, cam->ProjectionScale.y);

    
    //Get Position attribute and set it up
    GLint loc = glGetAttribLocation(program, "a_Position");
    glEnableVertexAttribArray(loc);
    glVertexAttribPointer(loc, 2, GL_FLOAT, GL_FALSE, 20, (void*)0);

    //UV Coord location set up
    GLint uvloc = glGetAttribLocation(program, "a_UV");
    if (uvloc != -1)
    {
        glEnableVertexAttribArray(uvloc);
        glVertexAttribPointer(uvloc, 2, GL_FLOAT, GL_FALSE, 20, (void*)8);
    }
    
    GLint locCol = glGetAttribLocation(program, "a_Color");
    if (locCol != -1)
    {
        glEnableVertexAttribArray(locCol);
        glVertexAttribPointer(locCol, 4, GL_UNSIGNED_BYTE, GL_TRUE, 20, (void*)16);
    }
    
    GLint PosOffsetLoc = glGetUniformLocation(program, "u_Position");
    glUniform2f(PosOffsetLoc, offsetPoition.x, offsetPoition.y);

    GLint iGlobalOffset = glGetUniformLocation(program, "iGlobalTime");
    glUniform1f(iGlobalOffset, systime);

    GLint iDateOffset = glGetUniformLocation(program, "iDate");
    glUniform4f(iDateOffset, 0.0f, 0.0f, 0.0f, systime);

    GLint iResOffset = glGetUniformLocation(program, "iResolution");
    glUniform3f(iResOffset, 1000.f, 800.f, 0.f);

	glUseProgram(program);


    if (m_Indices > 0)
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
        glDrawElements(GL_TRIANGLES, m_Indices, GL_UNSIGNED_BYTE, 0);
    }
    else 
    { 
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glDrawArrays(aglDrawType, 0, m_Vertices);
    }

    glBindVertexArray(0);

}

void Mesh::MakeCircle(float radius, fw::Colour col)
{

	float xr = radius;
	float yr = radius;
	float hr = radius * 0.75f;
	float z = 0.0f;

	fw::Vec2 vertices[] = 
	{
		fw::Vec2(xr, z),
		fw::Vec2(hr,hr),
		fw::Vec2(z, yr),
		fw::Vec2(-hr, hr),
		fw::Vec2(-xr,z),
		fw::Vec2(-hr,-hr),
		fw::Vec2(z, -yr),
		fw::Vec2( hr, -hr ),
	};

	Init(&vertices[0], fw::Colour(255, 0, 0), 8);
}

void Mesh::MakeTriangle(float scale, fw::Colour col, float divisable)
{
	fw::Vec2 points[3]
	{
		fw::Vec2(scale / divisable, 0.0f),
		fw::Vec2(0.0f, scale),
		fw::Vec2(-scale / divisable, 0.0f),
	};

	//This will bring the radius closer to the center for proper collision I hope
	for (int i = 0; i < 3; i++)
	{
		float y = points[i].y - (scale / 3.f); 
		points[i].y = y;
	}

	Init(points, col, 3);
}

void Mesh::MakeSquare(float scale, fw::Colour col)
{
	//fw::Vec2 points[4] =
	//{
	//	fw::Vec2(scale, scale),
	//	fw::Vec2(scale, -scale),
	//	fw::Vec2(-scale, -scale),
	//	fw::Vec2(-scale, scale),
	//};

	//These points put the origina in the middle and far points as 1
	fw::Vec2 points[4] =
	{
		fw::Vec2(scale, scale ),
		fw::Vec2(scale , 0),
		fw::Vec2(-0, -0),
		fw::Vec2(-0, scale),
	};

    fw::VertexFormat formats[] =
    {
        fw::VertexFormat(points[0], 1.f, 1.f, col),
        fw::VertexFormat(points[1], 1.f, 0.f, col),
        fw::VertexFormat(points[2], 0.f, 0.f, col),
        fw::VertexFormat(points[3], 0.f, 1.f, col),
    };

    uint8 indices[] =
    {
        0,1,2,0,3,2,
    };

	Init(formats, 4, &indices[0], 6);
    //Init(formats, 4);

}

