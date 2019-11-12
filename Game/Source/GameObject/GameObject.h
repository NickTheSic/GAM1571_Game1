#pragma once

class fw::ShaderProgram;
class Mesh;

enum class GameObjectTypes
{
	nulltype,
	tile,
	player,
};

    class GameObject
    {
    public:
		GameObject(Mesh* mesh, GLuint textureid, float radius = 0.5f);
		virtual ~GameObject();

		virtual void Draw(fw::ShaderProgram* sp, class Camera* cam);

		virtual void Update(float delta);

		void SetPosition(const fw::Vec2& pos);
		void SetPosition(const float& x, const float& y);
		fw::Vec2 GetPosition();

        void SetScale(const fw::Vec2& scale);
        void SetScale(const float& x, const float& y);
        fw::Vec2 GetScale();

		float GetRadius();

		GameObjectTypes GetType();

    protected:
        fw::Vec2 m_Position;
        fw::Vec2 m_Scale;
		Mesh* m_pMesh;

        GLuint m_TextureID;

		GameObjectTypes Type;

		float m_Radius; //for Collision detection

    private:


    };