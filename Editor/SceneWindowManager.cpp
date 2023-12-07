#include "SceneWindowManager.h"

Runtime::GameLoop* Editor::SceneWindowManager::sm_activePlayLoop = nullptr;
Runtime::GameLoop* Editor::SceneWindowManager::sm_sceneViewerLoop = nullptr;
bool Editor::SceneWindowManager::sm_playWindowOpen = false;
bool Editor::SceneWindowManager::sm_sceneViewerWindowOpen = false;


Editor::SceneWindowManager::SceneWindowManager() {
}

Editor::SceneWindowManager::~SceneWindowManager()
{
	if (sm_activePlayLoop) { delete sm_activePlayLoop; }
	if (sm_sceneViewerLoop) { delete sm_sceneViewerLoop; }
}
