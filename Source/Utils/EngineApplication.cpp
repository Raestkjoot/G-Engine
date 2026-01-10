#include "EngineApplication.h"

#include "Gameplay/Scene.h"
#include "Gameplay/SceneLoader.h"
//#include "Utils/ServiceLocator.h"
#include "Utils/Timer.h"
#include "Window.h"

#include "UI/ImGUIFrame.h"
#include "UI/SceneUI_SceneView.h"
#include "UI/SceneUI_MenuBar.h"
#include "UI/SceneUI_Hierarchy.h"
#include "UI/SceneUI_Inspector.h"
#include "UI/SceneUI_Stats.h"
#include "UI/SceneUI_Assets.h"

#include <glad/glad.h>
#include <nfd.h>
#include <imgui.h>

#include <iostream>
#include <filesystem>


void EngineApplication::Run() {
    std::cout << "Engine running" << std::endl;

    ImGUIFrame imGUIFrame;
    imGUIFrame.Initialize(*_window);

    // TODO: Setup audio

    // Setup game
    SetProjectPath(std::filesystem::current_path());
    LoadScene("MainScene.scene");
    // Setup Engine UI
    SceneUI_SceneView sceneView;
    SceneUI_MenuBar menuBar;
    SceneUI_Hierarchy hierarchy;
    SceneUI_Inspector inspector(&hierarchy);
    SceneUI_Assets assets;
    SceneUI_Stats stats;

    Timer updateTimer;
    float delta = updateTimer.Tick();

    NFD_Init();

    while (IsRunning()) {
        // TODO: input
        _window->Update();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // UI
        imGUIFrame.BeginFrame();
        //ImGui::ShowDemoWindow();
        assets.Update();
        sceneView.Update();
        menuBar.Update(_curScene);
        hierarchy.Update(_curScene);
        inspector.Update(_curScene);
        stats.AddDeltaTimeSample(delta);
        stats.Update();
        imGUIFrame.EndFrame();

        // Game Scene
        sceneView.BindFrameBuffer();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        delta = updateTimer.Tick();
        _curScene->Update(delta);

        sceneView.UnbindFrameBuffer();
    }

    imGUIFrame.Cleanup();
    NFD_Quit();
}

// TODO: Maybe these project functions should be put in a ProjectManager class.
// TODO: That class could then keep track of all the scenes that are in the project too
// TODO: Maybe with something like: unordered_map<name, path> _scenes.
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
