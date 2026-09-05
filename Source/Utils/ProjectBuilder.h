#pragma once

#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>

class ProjectBuilder
{
public:
	static void RebuildEngine() {
		RebuildEngine_System();
	}

	static void ExportGame() {
		std::cout << "Exporting game. Not yet implemented." << std::endl;
		RebuildEngine_POSIX();
	}

private:
	static void RebuildEngine_System() {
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

	static void RebuildEngine_POSIX() {
		std::cout << "Rebuild with POSIX" << std::endl;

		std::filesystem::path enginePath = std::filesystem::current_path()/"../..";
		std::filesystem::path buildPath = enginePath/"Build";

		// CONFIGURE
		{
			const char* argv[] = {
				"cmake",
				"-S", enginePath.c_str(),
				"-B", buildPath.c_str(),
				"-DCMAKE_BUILD_TYPE=Debug",
				nullptr
			};

			pid_t pid = fork();

			if (pid == -1) {
				std::cout << "REBUILD_ENGINE_POSIX: Fork failed in configuration step." << std::endl;
			}

			if (pid == 0) {
				execvp(*argv, const_cast<char* const*>(argv));
				std::cout << "REBUILD_ENGINE_POSIX: Execvp failed in configuration step." << std::endl;
				return;
			}

			int status = 0;
			waitpid(pid, &status, 0);

			if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
				std::cout << "REBUILD_ENGINE_POSIX: cmake configuration failed." << std::endl;
				return;
			}

			// BUILD
			{
				const char* argv[] = {
					"cmake",
					"--build", buildPath.c_str(),
					"--config", "Debug",
					nullptr
				};

				pid_t pid = fork();

				if (pid == -1) {
					std::cout << "REBUILD_ENGINE_POSIX: Fork failed in build step." << std::endl;
					return;
				}

				if (pid == 0) {
					execvp(*argv, const_cast<char* const*>(argv));
					std::cout << "REBUILD_ENGINE_POSIX: Execvp failed in build step." << std::endl;
					return;
				}

				int status = 0;
				waitpid(pid, &status, 0);

				if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
					std::cout << "REBUILD_ENGINE_POSIX: cmake build failed." << std::endl;
					return;
				}
			}

			std::cout << "Build SUCCEEDED." << std::endl;
		}
	}
};
