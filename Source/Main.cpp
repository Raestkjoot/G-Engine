#include "Utils/Application.h"
#include "Utils/EngineApplication.h"

#include <iostream>

int main() {
 #ifdef BUILD_DEBUG
    EngineApplication engine;
    engine.Run();
 #endif

 #ifdef BUILD_RELEASE
    Application game;
    game.Run();
 #endif
}
