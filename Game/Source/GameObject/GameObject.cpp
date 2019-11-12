#include "GamePCH.h"
#include "GameObject.h"
#include "Mesh/Mesh.h"
#include "Camera/Camera.h"
#include "AnInputController.h"

GameObject::GameObject(Mesh* mesh, GLuint texture, float radius)
{
	m_Position = fw::Vec2(0.0f, 0.0f);
    m_Scale = fw::Vec2(1.f, 1.f);
    m_TextureID = texture;
	m_pMesh = mesh;
	m_Radius = radius;
	Type = GameObjectTypes::nulltype;
}

GameObject::~GameObject()
{

}

void GameObject::Draw(fw::ShaderProgram* sp, Camera* cam)
{
	if (m_pMesh != nullptr)
	{
		//Bind Texture 1
		glActiveTexture(GL_TEXTURE0 + m_TextureID);
		glBindTexture(GL_TEXTURE_2D, m_TextureID);
		GLint locSampler1 = glGetUniformLocation(sp->GetProgram(), "u_Texture1");
		glUniform1i(locSampler1, m_TextureID);

		//Bind the Game Object scale
		GLint objScaleOffset = glGetUniformLocation(sp->GetProgram(), "u_ObjectScale");
		glUniform2f(objScaleOffset, m_Scale.x, m_Scale.y);

		m_pMesh->Draw(sp, m_Position, cam);
	}
}

void GameObject::Update(float delta)
{

}

GameObjectTypes GameObject::GetType()
{
	return Type;
}

void GameObject::SetPosition(const fw::Vec2& pos)
{
    m_Position = pos;
}

void GameObject::SetScale(const fw::Vec2& scale)
{
    m_Scale = scale;
}

void GameObject::SetScale(const float& x, const float& y)
{
    m_Scale = fw::Vec2(x, y);
}

fw::Vec2 GameObject::GetScale()
{
    return m_Scale;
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
