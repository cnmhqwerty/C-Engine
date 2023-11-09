#include "stdafx.h"
#include "GameLoop.h"
#include<iostream>
GameLoop::GameLoop() : m_timer(Timer()) {}
GameLoop::~GameLoop() {}

void GameLoop::RunLoop()
{
	m_timer.Reset();
	double previousTime = m_timer.Elapsed() * 1000.0;
	double lag = 0.0f;
	while (true) {

		double currentTime = m_timer.Elapsed() * 1000.0;
		double elapsed = currentTime - previousTime;
		previousTime = currentTime;
		lag += elapsed;
		while (lag >= m_msPerUpdate) {
			Update();
			lag -= m_msPerUpdate;
		}
		Render();
	}
}

void GameLoop::Start()
{
	std::cout << "START" << std::endl;

	//Things that only need to be activated once such as background music for audio
}

void GameLoop::HandleEvents()
{
	std::cout << "HANDLE EVENTS" << std::endl;

	// Loop stuff like:
	//  - Event system
	//      - Input
}

void GameLoop::Update()
{
	HandleEvents();
	std::cout << "UPDATE" << std::endl;

	// Loop stuff like:
	//  - Components
	//  - Objects
	//  - Generic script that scipring language can inherit (e.g. Monobehaviour in Unity)
	//  - Different audio sounds
}


void GameLoop::Render()
{
	// Loop stuff like:
	//  - Sprites
	std::cout << "RENDER" << std::endl;

	// VSYNC ? - Wouldn't impact the game as it is capped to update physics at 60fps
}

