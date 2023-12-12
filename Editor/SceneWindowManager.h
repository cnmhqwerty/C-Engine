#pragma once
#include "../Runtime/EngineRuntime.h"
#include "../Runtime/EditorRuntime.h"

namespace Editor {
	class SceneWindowManager {
		SceneWindowManager();
		~SceneWindowManager();
		
		static bool sm_playWindowOpen;
		static bool sm_sceneViewerWindowOpen;
	public:

		static void OpenSceneViewer() {
			// Run using 'EditorRuntime'

			// Check if window is open
			if (sm_sceneViewerWindowOpen) { return; }
			sm_sceneViewerWindowOpen = true;

			// Open editor window
			Runtime::EditorRuntime::GetGraphics()->ShowGraphicsWindow();

			// Check editor runtime loop exists
			Runtime::EditorRuntime::SetGameLoop(new Runtime::GameLoop(true));

			std::thread sceneViewerThread(&Runtime::GameLoop::RunLoop, Runtime::EditorRuntime::GetGameLoop());
			sceneViewerThread.detach();
		}


		static void OpenPlayWindow()
		{
			// Run using 'EngineRuntime'

			// Check if the window is open
			if (sm_playWindowOpen) { return; }
			sm_playWindowOpen = true;

			// Open window
			Runtime::EngineRuntime::GetGraphics()->ShowGraphicsWindow();

			// Check engine runtime loop exists
			Runtime::EngineRuntime::SetGameLoop(new Runtime::GameLoop());

			// Create thread
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, Runtime::EngineRuntime::GetGameLoop());
			gameWindowThread.detach();
		}

		static void ClosePlayWindow()
		{
			// Check window is open
			if (!sm_playWindowOpen) { return; }
			sm_playWindowOpen = false;

			// Exit loop
			Runtime::EngineRuntime::GetGameLoop()->ExitLoop();

			// Close window (UI)
			Runtime::EngineRuntime::GetGraphics()->HideGraphicsWindow();
		}

		static void PausePlayWindow()
		{
			// Check game window exists
			if (!sm_playWindowOpen) { return; }

			// Pause game loop
			Runtime::EngineRuntime::GetGameLoop()->PauseLoop();
		}
	};
}