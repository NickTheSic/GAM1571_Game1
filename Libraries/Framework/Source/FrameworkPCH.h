#ifndef __FrameworkPCH_H__
#define __FrameworkPCH_H__

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <windowsx.h>

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <math.h>

#include <map>
#include <vector>
#include <queue>

#include <GL/GL.h>
#include "GL/glext.h"
#include "GL/wglext.h"

#include "GL/GLExtensions.h"
#include "GL/WGLExtensions.h"

#include "..\Libraries\LodePNG\lodepng.h"
#include "..//Libraries/LodePNG/lodepng_util.h"
#include "..//Libraries/cJSON/cJSON.h"

#include "Framework.h"
#include "GameCore/GameCore.h"

#include "Utility/Helpers.h"
#include "Utility/ShaderProgram.h"

#include "EventManager/EventManager.h"

#include "Colour.h"
#include "Math/Vec2.h"
#include "Math/Random.h"
#include "VertexFormat/VertexFormat.h"

#endif //__FrameworkPCH_H__
