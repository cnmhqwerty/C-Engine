#pragma once
#include "../Runtime/GameLoop.h"
#include "../Runtime/EngineRuntime.h"

namespace Editor {
	class GameWindow {
		GameWindow();
		~GameWindow();
		
		static Runtime::GameLoop* sm_activeLoop;
		static bool sm_windowOpen;
	public:

		static void OpenWindow()
		{
			// Check if the window is open
			if (sm_windowOpen) { CloseWindow(); return; }
			sm_windowOpen = true;

			// Open window
			Runtime::EngineRuntime::GetGraphics()->ShowGraphicsWindow();

			// Create loop instance
			sm_activeLoop = new Runtime::GameLoop();

			// Create thread
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, sm_activeLoop);
			gameWindowThread.detach();
		}

		static void CloseWindow()
		{
			// Check window is open
			if (!sm_windowOpen) { return; }
			sm_windowOpen = false;

			// Exit loop
			sm_activeLoop->ExitLoop();

			// Delete game loop
			if (sm_activeLoop) { delete sm_activeLoop; }

			// Close window (UI)
			Runtime::EngineRuntime::GetGraphics()->HideGraphicsWindow();
		}

		static void PauseWindow()
		{
			// Check game window exists
			if (!sm_windowOpen) { return; }

			// Pause game loop
			sm_activeLoop->PauseLoop();
		}
	};
}