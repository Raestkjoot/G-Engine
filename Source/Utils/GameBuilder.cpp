#include "GameBuilder.h"

#include "Utils/ServiceLocator.h"
#include "EngineApplication.h"

#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

extern char** environ;

void GameBuilder::BuildGame() {
    std::string folderPath = static_cast<EngineApplication*>(ServiceLocator::GetApplication())->GetProjectPath().append("/TestingExport");

    RunCommand("mkdir", folderPath);
}

void GameBuilder::RunCommand(const std::string& command, const std::string& args) {
    pid_t pid;
    std::string projectPath = static_cast<EngineApplication*>(ServiceLocator::GetApplication())->GetProjectPath();
    char *argv[] = {const_cast<char*>(command.c_str()), const_cast<char*>(args.c_str()), nullptr};
    int status;
    std::string cmdPath = "/bin/" + command;
    status = posix_spawn(&pid, const_cast<char*>(cmdPath.c_str()), nullptr, nullptr, argv, environ);

    if (status == 0) {
        do {
          if (waitpid(pid, &status, 0) != -1) {
          } else {
            perror("waitpid");
            exit(1);
          }
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    } else {
        std::cout << "posix_spawn: " << strerror(status) << std::endl;
    }
}
