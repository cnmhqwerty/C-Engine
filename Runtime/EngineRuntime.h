#pragma once
#include "stdafx.h"
#include "HierachyManager.h"
#include "EventQueue.h"
#include "graphics.h"
#include "Physics.h"
#include "TagManager.h"
#include "GameLoop.h"

namespace Runtime {
	struct EngineRuntime {
		#pragma region Getters
		static GameLoop* GetGameLoop() { return sm_gameLoop; }
		static HierachyManager* GetHierarchy() { return sm_hierarchy; }
		static EventQueue* GetEventQueue() { return sm_eventQueue; }
		static Graphics::Graphics* GetGraphics() { return sm_graphics; }
		static Physics::PhysicsManager* GetPhysics() { return sm_physics; }
		static TagManager* GetTagManager() { return sm_tagManager; }

		#pragma endregion

		// --------------------------------------------------------------------------------------------------- //

		#pragma region Setters
		static void SetHierarchy(HierachyManager* newHierarchy)
		{
			delete sm_hierarchy;
			sm_hierarchy = newHierarchy;
		}
		static void SetGameLoop(GameLoop* newGameLoop)
		{
			delete sm_gameLoop;
			sm_gameLoop = newGameLoop;
		}
		static void SetTagManager(TagManager* newTagManager) {
			delete sm_tagManager;
			sm_tagManager = newTagManager;
		}
		#pragma endregion

	private:
		EngineRuntime() {}
		~EngineRuntime() {
			delete sm_gameLoop;
			delete sm_hierarchy;
			delete sm_eventQueue;
			delete sm_graphics;
			delete sm_physics;
			delete sm_tagManager;
		}

		// Static members
		static GameLoop* sm_gameLoop;
		static HierachyManager* sm_hierarchy;
		static EventQueue* sm_eventQueue;
		static Graphics::Graphics* sm_graphics;
		static Physics::PhysicsManager* sm_physics;
		static TagManager* sm_tagManager;
	};
}