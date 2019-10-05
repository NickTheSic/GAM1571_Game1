#pragma once

struct fw::Vec2;
class fw::ShaderProgram;
class Mesh;

    class GameObject
    {
    public:
		GameObject();
		virtual ~GameObject();

		void Draw(fw::ShaderProgram* sp);
		virtual void Update(double delta) = 0;

    protected:
        fw::Vec2 m_Position;

		Mesh* m_pMesh;

    private:
        static int NumberOfGameObjects;
    };