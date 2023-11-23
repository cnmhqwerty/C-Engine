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
			Update(m_msPerUpdate);
			lag -= m_msPerUpdate;
		}
		Render();
	}
}

void GameLoop::Start()
{
	std::cout << "START" << std::endl;

	//initialising graphics 
	//create a pointer to the heirarchy manager (most likely the editor version)

	

	//Things that only need to be activated once such as background music for audio
}

void GameLoop::HandleEvents()
{
	std::cout << "HANDLE EVENTS" << std::endl;

	// Loop stuff like:
	//  - Event system
	//      - Input
}


//add a fixedTime parameter to update  
void GameLoop::Update(double const deltaTime)
{
	HandleEvents();
	std::cout << "UPDATE" << std::endl;

	//loop through each object, if it has a sprite renderer component on it render it, if not leave it

	hierarchy->GetObjects();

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

