--Solutions
workspace "Game"
	location	"build"
	startproject "Game"
	configurations { "Debug", "Release"}
	systemversion "latest"
	filter "system:windows"
		platforms { "x64" }
		characterset"MBCS"
	
 -- Game Project
project "Game"
	location "build/Game"
	kind "WindowedApp"
	language "C++"
	debugdir "Game"
	toolset "v141"

	files
	{
		"Game/Source/**.cpp",
		"Game/Source/**.h",
		"Game/Data/Shaders/**.vert",
		"Game/Data/Shaders/**.frag",
		"premake5.lua",
		".gitignore",
		"GenerateProjectFiles.bat",
	}
	includedirs
	{
		"Games/Source",
	}
	links
	{
		"Framework",
		"opengl32",
	}

-- Framework Project=
project "Framework"
	location "build/Libraries/Framework"
	kind "StaticLib"
	language "C++"
	toolset "v141"

	files
	{
		"Libraries/Framework/Source/**.cpp",
		"Libraries/Framework/Source/**.h",
	}
	includedirs
	{
		"Libraries/Framework/Source",
	}
