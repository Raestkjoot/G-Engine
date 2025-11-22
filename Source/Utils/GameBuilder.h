#pragma once

#include <string>

class GameBuilder {
public:
    static void BuildGame();

private:
    static void RunCommand(const std::string& command, const std::string& args);
};
