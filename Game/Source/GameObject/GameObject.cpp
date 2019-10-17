#include "GamePCH.h"
#include "GameObject.h"
#include "Mesh/Mesh.h"

GameObject::GameObject(Mesh* mesh)
{
	m_Position = fw::Vec2(0.0f, 0.0f);
	m_pMesh = mesh;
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

void GameObject::Update(float delta)
{

}

