#pragma once
#include "HierachyManager.h"
#include "TagManager.h"
#include "graphics.h"
#include "GameLoop.h"

namespace Runtime {
	struct EditorRuntime {

		#pragma region Getters
		static GameLoop* GetGameLoop() { return sm_gameLoop; }
		static HierachyManager* GetHierarchy() { return sm_hierarchy; }
		static Graphics::Graphics* GetGraphics() { return sm_graphics; }
		static TagManager* GetTagManager() { return sm_tagManager; }
		#pragma endregion

		// --------------------------------------------------------------------------------------------------- //

		#pragma region Setters
		static void SetHierarchy(HierachyManager* newHierarchy) {
			delete sm_hierarchy;
			sm_hierarchy = newHierarchy;
		}
		static void SetGameLoop(GameLoop* newGameLoop) {
			delete sm_gameLoop;
			sm_gameLoop = newGameLoop;
		}
		#pragma endregion

	private:
		EditorRuntime() {}
		~EditorRuntime() {
			delete sm_gameLoop;
			delete sm_hierarchy;
			delete sm_graphics;
			delete sm_tagManager;
		}
		static GameLoop* sm_gameLoop;
		static HierachyManager* sm_hierarchy;
		static Graphics::Graphics* sm_graphics;
		static TagManager* sm_tagManager;
	};
}