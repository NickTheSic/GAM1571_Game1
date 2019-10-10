#pragma once

#include "..//..//Libraries/Framework/Source/FrameworkPCH.h"

typedef unsigned char uchar;
typedef unsigned int uint;
typedef unsigned char uint8;


#define SafeDelete(p); do{if (p != nullptr) {delete p; p = nullptr;}}while(0)

//Changing Scripts
//#include"Mesh/Mesh.h"
//#include "GameObject/GameObject.h"