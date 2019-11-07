---------------Solutions-----------------------
workspace "Game"
	location	"build"
	startproject "Game"
	configurations { "Debug", "Release"}
	filter "system:windows"
		platforms { "x64" }
		characterset"MBCS"
	
 ----------------- Game Project ---------------------
project "Game"
	location "build"
	kind "WindowedApp"
	language "C++"
	debugdir "Game"
	pchheader "GamePCH.h"
	pchsource "Game/Source/WinMain.cpp"

	files
	{
		"Game/Source/**.cpp",
		"Game/Source/**.h",
		"Game/Data/Shaders/**.vert",
		"Game/Data/Shaders/**.frag",
        "Game/Data/**.json",
		"premake5.lua",
		".gitignore",
		"GenerateProjectFiles.bat",
	}
	includedirs
	{
		"Game/Source",
	}
	links
	{
		"Framework",
		"opengl32",
	}

	filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"

------------------------- Framework Project---------------------
project "Framework"
	location "build"
	kind "StaticLib"
	language "C++"
	pchheader "FrameworkPCH.h"
	pchsource "Libraries/Framework/Source/Framework.cpp"

	files
	{
		"Libraries/Framework/Source/**.cpp",
		"Libraries/Framework/Source/**.h",
		"Libraries/Framework/Libraries/LodePNG/lodepng.cpp",
        "Libraries/Framework/Libraries/LodePNG/lodepng.h",
        "Libraries/Framework/Libraries/cJSON/cjson.c",
        "Libraries/Framework/Libraries/cJSON/cjson.h",
	}

	includedirs
	{
		"Libraries/Framework/Source",
	}

	filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"

	filter {"files:Libraries/Framework/Libraries/**"}
		flags "NoPCH"

	filter "files:Libraries/Framework/Libraries/LodePNG/**"
		disablewarnings {"4551", "4334", "4267"}
