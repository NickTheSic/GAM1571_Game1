#include <Windows.h>
#include "../../Libraries/Framework/Source/Framework.h"

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{

    fw::Framework* pFramework = new fw::Framework();

    pFramework->Init(1080, 600);
    pFramework->Run();
    pFramework->Shutdown();

    delete pFramework;
}
