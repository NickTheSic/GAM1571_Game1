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
            fw::Vec2(-.08f, 0.0f),
            fw::Vec2(-0.05f, 0.1f),
            fw::Vec2(0.0f, 0.04f),
            fw::Vec2(0.05f, 0.08f),
            fw::Vec2(.07f, 0.0f),
        };

        m_pMesh = new Mesh(grasspos, fw::Colour(0,255,0,255), sizeof(grasspos) / sizeof(grasspos[0]));

        m_Position = fw::Vec2(.0f, -1.f);
    }

    void Update(float delta) override
    {
        return;
    }

private:

};