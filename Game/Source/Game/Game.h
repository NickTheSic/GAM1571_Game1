#pragma once
#include "../..//Libraries/Framework/Source/FrameworkPCH.h"
#include "../Mesh/Mesh.h"

class Game : public fw::GameCore
{
public:
    Game(fw::Framework* fw);
    ~Game();

    void Init() override;

    void Update(double delta) override;
    void Draw() override;

private:
    fw::ShaderProgram* m_pShaderProgram;

	Mesh* m_Mesh1;
	Mesh* m_Mesh2;

};//End Class