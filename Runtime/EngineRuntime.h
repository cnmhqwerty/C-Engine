#pragma once
#include "stdafx.h"
#include "HierachyManager.h"
#include "EventQueue.h"
#include "graphics.h"

namespace Runtime {
	struct EngineRuntime {

		// Getters
		static HierachyManager* GetHierarchy() { return sm_hierarchy; }
		static EventQueue* GetEventQueue() { return sm_eventQueue; }
		static Graphics::Graphics* GetGraphics() { return sm_graphics; }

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
		}

		// Static members
		static HierachyManager* sm_hierarchy;
		static EventQueue* sm_eventQueue;
		static Graphics::Graphics* sm_graphics;
	};
}