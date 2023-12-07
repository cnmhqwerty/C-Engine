#pragma once
#include "Editor.h"
#include "SceneWindowManager.h"
#include "Docking.h"

#include "HierachyManager.h"
#include "EventQueue.h"
#include "TagManager.h"
#include "graphics.h"
#include "Physics.h"

namespace Runtime {
	struct EditorRuntime {

		static HierachyManager* GetHierarchy() { return sm_hierarchy; }
		static EventQueue* GetEventQueue() { return sm_eventQueue; }
		static Graphics::Graphics* GetGraphics() { return sm_graphics; }
		static Physics::PhysicsManager* GetPhysics() { return sm_physics; }
		static TagManager* GetTagManager() { return sm_tagManager; }

		static void RunEditor() {
			//Editor::Scene
			Editor::SceneWindowManager::OpenSceneViewer();

			// Editor
			Editor::RunDemo();
			Editor::Docking();
			Editor::PreDockTest();
			Editor::DefaultLayout();
		}

	private:
		EditorRuntime() {}
		~EditorRuntime() {

		}
		static HierachyManager* sm_hierarchy;
		static EventQueue* sm_eventQueue;
		static Graphics::Graphics* sm_graphics;
		static Physics::PhysicsManager* sm_physics;
		static TagManager* sm_tagManager;
	};
}