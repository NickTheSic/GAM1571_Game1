#pragma once

class fw::ShaderProgram;
class Mesh;

    class GameObject
    {
    public:
		GameObject(Mesh* mesh, float radius = 0.5f);
		virtual ~GameObject();

		virtual void Draw(fw::ShaderProgram* sp, class Camera* cam);
		virtual void Update(float delta) = 0;

		void SetPosition(const fw::Vec2& pos);
		void SetPosition(const float& x, const float& y);
		fw::Vec2 GetPosition();

		float GetRadius();

    protected:
        fw::Vec2 m_Position;
		Mesh* m_pMesh;

		float m_Radius; //for Collision detection

    private:


    };