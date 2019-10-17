#pragma once

#include "GamePCH.h"
#include <math.h>
#include "Mesh/Mesh.h"
#include "GameObject/GameObject.h"

class Circle : public GameObject
{
public:
	Circle()
	{

		float DoublePi = 6.282f;//For a full circle
		float increment = 0.52f;// My incrememnt that will give me about 12 points

		std::vector<fw::Vec2> points;

		for (float i = 0; i < DoublePi; i += increment) //6.243 is 2 Pi for radians
		{
			float x = cosf(i);
			float y = sinf(i);

			points.push_back(fw::Vec2(x, y));
		}

		m_pMesh->Init(points.data(), fw::Colour(0, 0, 255, 255), sizeof(points) / sizeof(points[0]));

	}
	~Circle()
	{

	}

	void Draw(fw::ShaderProgram* sp)
	{
		m_pMesh->Draw(sp, m_Position, GL_LINE_LOOP);
	}

private:

};