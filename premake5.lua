workspace "Jellybunny"
	architecture "x64"
	startproject "StageTest"

	configurations
	{
		"Debug",
		"Release",
		"Dist"
	}

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

IncludeDir = {}
IncludeDir["GLFW"] = "Jellybunny/vendor/GLFW/include"
IncludeDir["Glad"] = "Jellybunny/vendor/Glad/include"
IncludeDir["ImGui"] = "Jellybunny/vendor/imgui"

include "Jellybunny/vendor/GLFW"
include "Jellybunny/vendor/Glad"
include "Jellybunny/vendor/imgui"

project "Jellybunny"
	location "Jellybunny"
	kind "StaticLib"
	language "C++"

	pchheader "jbpch.h"
	pchsource "Jellybunny/Source/jbpch.cpp"

	targetdir("bin/" .. outputdir .. "/%{prj.name}")
	objdir("bin-int/" .. outputdir .. "/%{prj.name}")

	files
	{
		"%{prj.name}/Source/**.h",
		"%{prj.name}/Source/**.cpp",
	}

	includedirs
	{
		"%{prj.name}/Source",
		"%{IncludeDir.GLFW}",
		"%{IncludeDir.Glad}",
		"%{IncludeDir.ImGui}"
	}

	links
	{
		"GLFW",
		"Glad",
		"opengl32.lib",
		"ImGui"
	}

	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "10.0.19041.0"

		defines
		{
			"JB_PLATFORM_WINDOWS",
			"_CRT_SECURE_NO_WARNINGS",
			"GLFW_INCLUDE_NONE"
		}

	filter "configurations:Debug"
		symbols "On"
		defines
		{
			"JB_DEBUG"
		}

	filter "configurations:Release"
		optimize "On"
		defines
		{
			"JB_RELEASE"
		}

	filter "configurations:Dist"
		optimize "On"
		defines
		{
			"JB_DIST"
		}

project "StageTest"
	location "Sandbox"
	kind "ConsoleApp"
	language "C++"

	targetdir("bin/" .. outputdir .. "/%{prj.name}")
	objdir("bin-int/" .. outputdir .. "/%{prj.name}")

	files
	{
		"%{prj.name}/Source/**.h",
		"%{prj.name}/Source/**.cpp",
	}

	includedirs
	{
		"Jellybunny/Source",
		"%{prj.name}/Source",
		"%{IncludeDir.Glad}"
	}

	links
	{
		"Jellybunny"
	}

	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "10.0.19041.0"

		defines
		{
			"JB_PLATFORM_WINDOWS"
		}

	filter "configurations:Debug"
		symbols "On"
		defines
		{
			"JB_DEBUG"
		}

	filter "configurations:Release"
		optimize "On"
		defines
		{
			"JB_RELEASE"
		}

	filter "configurations:Dist"
		optimize "On"
		defines
		{
			"JB_DIST"
		}