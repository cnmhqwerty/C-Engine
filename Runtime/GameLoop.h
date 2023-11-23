#pragma once
#include "stdafx.h"
#include <iostream>
#include <chrono>
#include <thread>
#include "Timer.h"
#include "HierachyManager.h"
#include "../Graphics/graphics.h"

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
	
	//reference to the hierarchy so we can get the objects within
	Runtime::HierachyManager* hierarchy;

	Graphics::Graphics* graphics;
};