#include "GamePCH.h"
#include "GameObject/GameObject.h"
#include "Mesh/Mesh.h"

class Star : public GameObject
{
public:
    Star()
    {
        fw::Vec2 starpoints[] =
        {
            fw::Vec2(0.0,-0.1f),
            fw::Vec2(0.2f, -0.2f),
            fw::Vec2(0.1f, -0.1f),
            fw::Vec2(0.2f, 0.0f),
            fw::Vec2(0.1f,0.0f),
            fw::Vec2(0.f, 0.1f),
            fw::Vec2(-0.1f, 0.0f),
            fw::Vec2(-0.2f, 0.0f),
            fw::Vec2(-0.1f, -0.1f),
            fw::Vec2(-0.2f,-0.2f),
        };

        m_pMesh = new Mesh();
        m_pMesh->Init(starpoints, fw::Colour(100, 100, 0, 255), sizeof(starpoints) / sizeof(starpoints[0]));
    }

    void Update(float delta) override
    {
        return;
    }

private:

};