#include "GamePCH.h"
#include "GameObject/GameObject.h"
#include "Mesh/Mesh.h"

//TODO: Add playercontroller that moves the player

class Player : public GameObject
{
public:
    Player()
    {
        fw::Vec2 playerPoints[] =
        {
            //Body
            fw::Vec2(0.0f,0.0f), //Center
            fw::Vec2(-0.3f,0.0f), //First Vertex
            fw::Vec2(-0.2f,0.0f),
            fw::Vec2(-0.2f,-0.2f),
            fw::Vec2(0.2f,-0.2f),
            fw::Vec2(0.2f, 0.0f),
            fw::Vec2(0.3f,0.0f),
            fw::Vec2(0.3f,0.1f),

            //Head
            fw::Vec2(0.2f,0.1f),
            fw::Vec2(0.25f, 0.2f),
            fw::Vec2(0.0, 0.7f),
            fw::Vec2(-0.25f,0.2f),
            fw::Vec2(-0.2f,.1f),

            fw::Vec2(-0.3f, 0.1f), //Last Vertex
        };

        m_pMesh = new Mesh();
        m_pMesh->Init(playerPoints, fw::Colour(100, 0, 100, 255), sizeof(playerPoints) / sizeof(playerPoints[0]));

    }

    void Update(float delta) override
    {
        //m_Position.x = 100 * delta;
        return;
    }

private:
};