#pragma once

struct fw::Vec2;
class fw::ShaderProgram;
class Mesh;
class AnInputController;

    class GameObject
    {
    public:
		GameObject(Mesh* mesh, float radius = 0.5f);
		virtual ~GameObject();

		virtual void Draw(fw::ShaderProgram* sp);
		virtual void Update(float delta);

		void SetInputController(AnInputController* aic);

		void SetPosition(const fw::Vec2& pos);
		fw::Vec2 GetPosition();

    protected:
        fw::Vec2 m_Position;
		Mesh* m_pMesh;

		AnInputController* m_AIC;

		float m_Radius; //for Collision detection

    private:

    };