#include "GamePCH.h"
#include "GameObject/GameObject.h"
#include "Mesh/Mesh.h"

class Grass : public GameObject
{
public:
    Grass()
    {
        fw::Vec2 grasspos[] =
        {
            fw::Vec2(-1.f, -1.0f),
            fw::Vec2(1.f, -1.f),
            fw::Vec2(1.0f, 1.04f),
            fw::Vec2(-1.05f, 1.08f),
        };

        m_pMesh = new Mesh();
        m_pMesh->Init(grasspos, fw::Colour(0, 255, 0, 255), sizeof(grasspos) / sizeof(grasspos[0]));

        m_Position = fw::Vec2(.0f, -1.f);
    }

    void Update(float delta) override
    {
        return;
    }

private:

};