#pragma once

struct fw::Vec2;
class fw::ShaderProgram;
class Mesh;

    class GameObject
    {
    public:
		GameObject(Mesh* mesh);
		virtual ~GameObject();

		virtual void Draw(fw::ShaderProgram* sp);
		virtual void Update(float delta);

        void SetPosition(const fw::Vec2& pos);

    protected:
        fw::Vec2 m_Position;
		Mesh* m_pMesh;

    private:

    };