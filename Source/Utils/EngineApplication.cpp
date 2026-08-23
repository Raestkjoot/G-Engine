#include "EngineApplication.h"

#include "Gameplay/Scene.h"
#include "Gameplay/SceneLoader.h"
//#include "Utils/ServiceLocator.h"
#include "Utils/Timer.h"
#include "Window.h"

#include "Editor/EditorUI.h"

#include <glad/glad.h>
#include <nfd.h>
#include <imgui.h>

#include <iostream>
#include <filesystem>


void EngineApplication::Run() {
    std::cout << "Engine running" << std::endl;

    // TODO: Setup audio

    // Setup game
    SetProjectPath(std::filesystem::current_path());
    LoadScene("MainScene.scene");
    // Setup Engine UI
	EditorUI editorUI;

    Timer updateTimer;
    float delta = updateTimer.Tick();

    NFD_Init();

    while (IsRunning()) {
        // TODO: input
        _window->Update();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

		  editorUI.RegisterDeltaTime(delta);
		  editorUI.Begin();

        delta = updateTimer.Tick();
        _curScene->Update(delta);

		  editorUI.End();
    }

    NFD_Quit();
}

// TODO: Maybe these project functions should be put in a ProjectManager class.
// TODO: That class could then keep track of all the scenes that are in the project too
// TODO: Maybe with something like: unordered_map<name, path> _scenes.
// TODO: Make sure the project path is the actual project path (engine vs game vs where the terminal ran it from)
std::string EngineApplication::GetProjectPath() {
    return _projectPath;
}

void EngineApplication::SetProjectPath(const std::string& path) {
    _projectPath = path;
    std::filesystem::path assetsPath = _projectPath / "Assets";

    if (std::filesystem::exists(assetsPath)) {
        std::filesystem::current_path(assetsPath);
        // TODO: open the main scene. (Maybe we open a file instead of a folder,
        // TODO: that file is then a project file that specifies the main scene.)
    } else {
        std::cout << "Assets directory not found in project folder!" << std::endl;
    }
}
