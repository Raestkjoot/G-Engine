#pragma once

#include <iostream>
#include <cstdlib>

class ProjectBuilder
{
public:
	static void RebuildEngine() {
		std::cout << "Rebuilding engine." << std::endl;
		// TODO: We want a better way to get the source path. This can give the wrong path if we start it from the terminal from another folder (./Build/Hello will start from ., rather than Build)
		std::filesystem::path enginePath = std::filesystem::current_path()/"../..";
		std::filesystem::path buildPath = enginePath/"Build";
		std::string cmakeConfig = "cmake -S " + enginePath.string() + " -B " + buildPath.string() + " -DCMAKE_BUILD_TYPE=Debug";
		std::string cmakeBuild = "cmake --build " + buildPath.string() + " --config Debug";
		std::system(cmakeConfig.c_str());
		std::system(cmakeBuild.c_str());
		std::cout << "Done" << std::endl;
	}

	static void ExportGame() {
		std::cout << "Exporting game. Not yet implemented." << std::endl;
	}
};
