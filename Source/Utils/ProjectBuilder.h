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

	static void ExecuteCommand(std::vector<std::string>& args) {
		pid_t pid = fork();
		if (pid == -1) {
			std::cout << "EXECUTE_POSIX: Forking failed." << std::endl;
			return;
		}

		if (pid == 0) {
			std::vector<char*> argv;
			for (auto& s : args) {
				argv.push_back(s.data());
			}
			argv.push_back(nullptr);

			execvp(argv[0], argv.data());
			std::cout << "EXECUTE_POSIX: Execvp failed." << std::endl;
			return;
		}

		int status = 0;
		waitpid(pid, &status, 0);
		if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
			std::cout << "EXECUTE_POSIX: Command failed." << std::endl;
			return;
		}
	}

	static void RebuildEngine_POSIX() {
		std::cout << "Rebuild with POSIX" << std::endl;

		std::filesystem::path enginePath = std::filesystem::current_path()/"../..";
		std::filesystem::path buildPath = enginePath/"Build";

		// CONFIGURE
		{
			std::vector<std::string> args = {
				"cmake",
				"-S", enginePath,
				"-B", buildPath,
				"-DCMAKE_BUILD_TYPE=Debug",
			};

			ExecuteCommand(args);
		}

		// BUILD
		{
			std::vector<std::string> args = {
				"cmake",
				"--build", buildPath,
				"--config", "Debug",
			};

			ExecuteCommand(args);

			std::cout << "Build SUCCEEDED." << std::endl;
		}
	}
};
