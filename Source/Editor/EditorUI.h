#pragma once

class ImGUIFrame;
class SceneUI_SceneView;
class SceneUI_MenuBar;
class SceneUI_Hierarchy;
class SceneUI_Inspector;
class SceneUI_Assets;
class SceneUI_Stats;

class EditorUI {
public:
	EditorUI();
	~EditorUI();

	void Begin();
	void End();
	void RegisterDeltaTime(float delta);

private:
	ImGUIFrame* _imGUIFrame = nullptr;
	SceneUI_SceneView* _sceneView = nullptr;
	SceneUI_MenuBar* _menuBar = nullptr;
	SceneUI_Hierarchy* _hierarchy = nullptr;
	SceneUI_Inspector* _inspector = nullptr;
	SceneUI_Assets* _assets = nullptr;
	SceneUI_Stats* _stats = nullptr;
};
