#include "stdafx.h"
#include "GameLoop.h"
#include "GameObject.h"
#include "Component.h"
#include "ComponentLibrary.h"
#include<iostream>

GameLoop::GameLoop() : m_timer(Timer()) {}
GameLoop::~GameLoop() {}

void GameLoop::RunLoop()
{
	m_timer.Reset();
	double previousTime = m_timer.Elapsed() * 1000.0;
	double lag = 0.0f;
	Start();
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
	
	//find the heirarchy manager
	hierarchy = new Runtime::HierachyManager();
	
	//loop through object and components and run start
	for (Runtime::GameObject* o : hierarchy->GetObjects())
	{
		o->Start();
		for (Runtime::Component* c : o->GetComponents())
		{
			c->Start();
		}
	}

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

	//loop through all the objects and update them and all its components excluding the sprite renderer
	for (Runtime::GameObject* o : hierarchy->GetObjects())
	{
		o->Update();
		for (Runtime::Component* c : o->GetComponents())
		{	
			c->Update();
		}
	}

	// Loop stuff like:
	//  - Components
	//  - Objects
	//  - Generic script that scipring language can inherit (e.g. Monobehaviour in Unity)
	//  - Different audio sounds
}


void GameLoop::Render()
{
	std::cout << "RENDER" << std::endl;

	//loop through each object, if it has a sprite renderer component on it render it, if not leave it
	for (Runtime::GameObject * o : hierarchy->GetObjects())
	{
		Runtime::SpriteRendererComponent* c = o->GetComponent<Runtime::SpriteRendererComponent>();
		if (c != nullptr)
		{
			(dynamic_cast<Runtime::SpriteRendererComponent*>(c))->DrawSprite();

		}
	}
}

