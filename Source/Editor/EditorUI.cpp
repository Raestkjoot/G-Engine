#include "EditorUI.h"

#include "Editor/ImGUIFrame.h"
#include "Editor/SceneUI_SceneView.h"
#include "Editor/SceneUI_MenuBar.h"
#include "Editor/SceneUI_Hierarchy.h"
#include "Editor/SceneUI_Inspector.h"
#include "Editor/SceneUI_Stats.h"
#include "Editor/SceneUI_Assets.h"

#include "Utils/Application.h"
#include "Utils/ServiceLocator.h"

EditorUI::EditorUI() 
	: _imGUIFrame(new ImGUIFrame())
	, _sceneView(new SceneUI_SceneView())
	, _menuBar(new SceneUI_MenuBar())
	, _hierarchy(new SceneUI_Hierarchy())
	, _inspector(new SceneUI_Inspector(_hierarchy))
	, _assets(new SceneUI_Assets())
	, _stats(new SceneUI_Stats()) {
	_imGUIFrame->Initialize(*ServiceLocator::GetApplication()->GetWindow());
}

EditorUI::~EditorUI() {
	_imGUIFrame->Cleanup();
}

void EditorUI::Begin() {
	Scene* scene = ServiceLocator::GetApplication()->GetScene();

	_imGUIFrame->BeginFrame();
	//ImGui::ShowDemoWindow();
	_assets->Update();
	_sceneView->Update();
	_menuBar->Update(scene);
	_hierarchy->Update(scene);
	_inspector->Update(scene);
	_stats->Update();
	_imGUIFrame->EndFrame();

	// Bind scene view's frame buffer so the game gets rendered in it.
	_sceneView->BindFrameBuffer();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
}

void EditorUI::End() {
	_sceneView->UnbindFrameBuffer();
}

void EditorUI::RegisterDeltaTime(float delta) {
	_stats->AddDeltaTimeSample(delta);
}
