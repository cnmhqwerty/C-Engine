#pragma once
#include "stdafx.h"
#include <iostream>
#include <chrono>
#include <thread>
#include "Timer.h"
#include "HierachyManager.h"
#include "../Graphics/graphics.h"
#include "EngineRuntime.h"

namespace Runtime {
	class GameLoop {
	public:
		// Singleton
		GameLoop();
		~GameLoop();
		void RunLoop();

	private:
		// Loop Functions
		void HandleEvents();
		void Update(double const fixedUpdate);
		void Render();
		void Start();

		// Time variables
		Timer m_timer;
		double const m_msPerUpdate = 16.6f;

		// Singleton instance
		static GameLoop* sm_instance;
	};
}