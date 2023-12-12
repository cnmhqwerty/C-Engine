#pragma once
#include "stdafx.h"
#include "HierachyManager.h"
#include "EventQueue.h"
#include "graphics.h"
#include "Physics.h"
#include "TagManager.h"

namespace Runtime {
	struct EngineRuntime {
		// Getters
		static HierachyManager* GetHierarchy() { return sm_hierarchy; }
		static EventQueue* GetEventQueue() { return sm_eventQueue; }
		static Graphics::Graphics* GetGraphics() { return sm_graphics; }
		static Physics::PhysicsManager* GetPhysics() { return sm_physics; }
		static TagManager* GetTagManager() { return sm_tagManager; }

		// Setters
		static void SetHierarchy(HierachyManager* newHierarchy)
		{
			delete sm_hierarchy;
			sm_hierarchy = newHierarchy;
		}

	private:
		EngineRuntime() {}
		~EngineRuntime() {
			delete sm_hierarchy;
			delete sm_eventQueue;
			delete sm_graphics;
			delete sm_physics;
			delete sm_tagManager;
		}

		// Static members
		static HierachyManager* sm_hierarchy;
		static EventQueue* sm_eventQueue;
		static Graphics::Graphics* sm_graphics;
		static Physics::PhysicsManager* sm_physics;
		static TagManager* sm_tagManager;
	};
}