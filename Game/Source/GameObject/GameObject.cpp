#include "GamePCH.h"
#include "GameObject.h"
#include "Mesh/Mesh.h"
#include "Camera/Camera.h"
#include "AnInputController.h"

GameObject::GameObject(Mesh* mesh, float radius)
{
	m_Position = fw::Vec2(0.0f, 0.0f);
	m_pMesh = mesh;
	m_AIC = nullptr;
	m_Radius = radius;
	m_Type = GOType::NullGOType;

	dbg_rad_line = new Mesh();
	fw::Vec2 Zero = fw::Vec2(0.f, 0.f);
	fw::Vec2 line[] =
	{
		Zero,
		fw::Vec2(0.0f, m_Radius),
		Zero,
		fw::Vec2(m_Radius, 0.0f),
		Zero,
		fw::Vec2(0.0f, -m_Radius),
		Zero,
		fw::Vec2(-m_Radius, 0.0f),
	};
	dbg_rad_line->Init(line, fw::Colour(0,0,0,255), 8);
}

GameObject::~GameObject()
{
	SafeDelete(dbg_rad_line);
}

void GameObject::Draw(fw::ShaderProgram* sp, Camera* cam)
{
	glLineWidth(2.0f);

	m_pMesh->Draw(sp, m_Position, cam);

	dbg_rad_line->Draw(sp, m_Position, cam, GL_LINES);
}

void GameObject::SetPosition(const fw::Vec2& pos)
{
    m_Position = pos;
}

void GameObject::SetPosition(const float& x, const float& y)
{
	m_Position = fw::Vec2(x, y);
}

fw::Vec2 GameObject::GetPosition()
{
	return	m_Position;
}

void GameObject::SetType(GOType t)
{
	m_Type = t;
}

GOType GameObject::GetGOType()
{
	return m_Type;
}

void GameObject::Update(float delta)
{
	if (m_AIC != nullptr)
	{
		m_AIC->Update(delta);
	}
}

void GameObject::SetInputController(AnInputController* aic)
{
	m_AIC = aic;
}

float GameObject::GetRadius()
{
	return m_Radius;
}
