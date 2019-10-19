#include "GamePCH.h"
#include "GameObject.h"
#include "Mesh/Mesh.h"
#include "AnInputController.h"

GameObject::GameObject(Mesh* mesh, float radius)
{
	m_Position = fw::Vec2(0.0f, 0.0f);
	m_pMesh = mesh;
	m_AIC = nullptr;
	m_Radius = radius;
}

GameObject::~GameObject()
{

}

void GameObject::Draw(fw::ShaderProgram* sp)
{
	m_pMesh->Draw(sp, m_Position);
}

void GameObject::SetPosition(const fw::Vec2& pos)
{
    m_Position = pos;
}

fw::Vec2 GameObject::GetPosition()
{
	return	m_Position;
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

