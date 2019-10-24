#pragma once

struct fw::Vec2;
class fw::ShaderProgram;
class Mesh;
class AnInputController;

enum class GOType
{
	Player,
	Enemy,
	Goal,
	NullGOType
};

    class GameObject
    {
    public:
		GameObject(Mesh* mesh, float radius = 0.5f);
		virtual ~GameObject();

		virtual void Draw(fw::ShaderProgram* sp, class Camera* cam);
		virtual void Update(float delta);

		void SetInputController(AnInputController* aic);

		void SetPosition(const fw::Vec2& pos);
		void SetPosition(const float& x, const float& y);
		fw::Vec2 GetPosition();

		void SetType(GOType t);
		GOType GetGOType();

		float GetRadius();

    protected:
        fw::Vec2 m_Position;
		Mesh* m_pMesh;

		Mesh* dbg_rad_line;

		AnInputController* m_AIC;

		float m_Radius; //for Collision detection
		GOType m_Type;

    private:


    };