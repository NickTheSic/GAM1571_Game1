#pragma once

#include "..//..//Libraries/Framework/Source/FrameworkPCH.h"

typedef unsigned char uchar;
typedef unsigned int uint; //i don't know if I have used it yet
typedef unsigned int uint32;
typedef unsigned char uint8;
#define no false;
#define off false;
#define yes true;
#define on true;


#define SafeDelete(p); do{if (p != nullptr) {delete p; p = nullptr;} }while(0)

//Changing Scripts
#include"Mesh/Mesh.h"
#include "GameObject/GameObject.h"