#include "GamePCH.h"
#include <Windows.h>
#include "Game/Game.h"


typedef float (MathOperationFunction)(float v1, float v2);

float add(float v1, float v2)
{
    return v1 + v2;
}

float minus(float v1, float v2)
{
    return v1 - v2;
}


int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{

    MathOperationFunction* pop;
    pop = &add;
    float i = pop(10, 5);
    pop = &minus;
    float k = pop(10, 5);

    fw::Framework* pFramework = new fw::Framework();

    fw::GameCore* pGame = new Game(pFramework);

    pFramework->Init(1000, 800);

    pGame->Init();

    pFramework->Run(pGame);
    pFramework->Shutdown();

    fw::Vec2 one(1, 1);

    SafeDelete(pGame);
    SafeDelete(pFramework);
}
