#pragma once
#include "../Runtime/Serializer.h"

namespace Editor {
	class SceneWindowManager {
		SceneWindowManager();
		~SceneWindowManager();
		
		static bool sm_playWindowOpen;
	public:
		static void OnEditorLoadUp() {
			// Set editor loop
			Runtime::EngineRuntime::SetGameLoop(new Runtime::GameLoop(true));
			// Update window title
			Runtime::EngineRuntime::GetGraphics()->SetGraphicsWindowTitle("TTE - Editor: CHOO CHOO!");

			// Create thread for Editor Render loop
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, Runtime::EngineRuntime::GetGameLoop());
			gameWindowThread.detach();
		}
		static void OpenPlayWindow()
		{
			// Check if the window is open
			if (sm_playWindowOpen) { return; }
			sm_playWindowOpen = true;

			// Serialize Tags
			Runtime::Serializer::SerializeTags(Runtime::EngineRuntime::GetTagManager());
			// Serialize the hierarchy
			Runtime::Serializer::SerializeHierarchy(Runtime::EngineRuntime::GetHierarchy(), "Assets/PlayModeSave.txt");
			
			// Open window
			Runtime::EngineRuntime::GetGraphics()->ShowGraphicsWindow();

			// Check engine runtime loop exists
			Runtime::EngineRuntime::SetGameLoop(new Runtime::GameLoop());

			// Create thread
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, Runtime::EngineRuntime::GetGameLoop());
			gameWindowThread.detach();

			// Update window title
			Runtime::EngineRuntime::GetGraphics()->SetGraphicsWindowTitle("TTE - Play Mode: CHOO CHOO!");
		}

		static void ClosePlayWindow()
		{
			// Check play window is open
			if (!sm_playWindowOpen) { return; }
			sm_playWindowOpen = false;

			// Exit loop
			Runtime::EngineRuntime::GetGameLoop()->ExitLoop();
			// Set new game loop (editor loop)
			Runtime::EngineRuntime::SetGameLoop(new Runtime::GameLoop(true));

			// Deserialize hierarchy and tags
			Runtime::EngineRuntime::SetTagManager(Runtime::Serializer::DeserializeTags());
			Runtime::EngineRuntime::SetHierarchy(Runtime::Serializer::DeserializeFile(L"Assets/PlayModeSave.txt"));

			// Update window title
			Runtime::EngineRuntime::GetGraphics()->SetGraphicsWindowTitle("TTE - Editor: CHOO CHOO!");

			// Create thread for Editor Render loop
			std::thread gameWindowThread(&Runtime::GameLoop::RunLoop, Runtime::EngineRuntime::GetGameLoop());
			gameWindowThread.detach();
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