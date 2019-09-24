#include <Windows.h>
#include "../..//Libraries/Framework/Source/FrameworkPCH.h"
#include "Game/Game.h"

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{

    fw::Framework* pFramework = new fw::Framework();

    //TODO Pass in Framework pointer?
    fw::GameCore* pGame = new Game(pFramework);


    pFramework->Init(1000, 800);

    pGame->Init();

    pFramework->Run(pGame);
    pFramework->Shutdown();


    delete pGame;
    delete pFramework;
}
