#pragma once
#include "../Runtime/GameLoop.h"
#include "../Runtime/EngineRuntime.h"

namespace Editor {
	class SceneWindowManager {
		SceneWindowManager();
		~SceneWindowManager();
		
		static Runtime::GameLoop* sm_activePlayLoop;
		static Runtime::GameLoop* sm_sceneViewerLoop;
		static bool sm_playWindowOpen;
		static bool sm_sceneViewerWindowOpen;
	public:

		static void OpenSceneViewer() {

			// Check if window is open
			if (sm_sceneViewerWindowOpen) { return; }
			sm_sceneViewerWindowOpen = true;

			if (sm_sceneViewerLoop) {
				delete sm_sceneViewerLoop;
			}
			sm_sceneViewerLoop = new Runtime::GameLoop(true);

			std::thread sceneViewerThread(&Runtime::GameLoop::RunLoop, sm_sceneViewerLoop);
			sceneViewerThread.detach();
		}


		static void OpenPlayWindow()
		{
			// Check if the window is open
			if (sm_playWindowOpen) { return; }
			sm_playWindowOpen = true;

			// Open window
			Runtime::EngineRuntime::GetGraphics()->ShowGraphicsWindow();

			// Create loop instance
			sm_activePlayLoop = new Runtime::GameLoop();

			// Create thread
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, sm_activePlayLoop);
			gameWindowThread.detach();
		}

		static void ClosePlayWindow()
		{
			// Check window is open
			if (!sm_playWindowOpen) { return; }
			sm_playWindowOpen = false;

			// Exit loop
			sm_activePlayLoop->ExitLoop();

			// Delete game loop
			if (sm_activePlayLoop) { delete sm_activePlayLoop; }

			// Close window (UI)
			Runtime::EngineRuntime::GetGraphics()->HideGraphicsWindow();
		}

		static void PausePlayWindow()
		{
			// Check game window exists
			if (!sm_playWindowOpen) { return; }

			// Pause game loop
			sm_activePlayLoop->PauseLoop();
		}
	};
}