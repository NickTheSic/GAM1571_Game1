#include "GamePCH.h"
#include "GameObject.h"
#include "Mesh/Mesh.h"
#include "Camera/Camera.h"
#include "AnInputController.h"

GameObject::GameObject(Mesh* mesh, float radius)
{
	m_Position = fw::Vec2(0.0f, 0.0f);
	m_pMesh = mesh;
	m_Radius = radius;
}

GameObject::~GameObject()
{

}

void GameObject::Draw(fw::ShaderProgram* sp, Camera* cam)
{
	m_pMesh->Draw(sp, m_Position, cam);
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

float GameObject::GetRadius()
{
	return m_Radius;
}
