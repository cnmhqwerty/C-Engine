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
	
	//loop through object and components and run start
	for (Runtime::GameObject* o : Runtime::EngineRuntime::GetHierarchy()->GetObjects())
	{
		o->Start();
		for (Runtime::Component* c : o->GetComponents())
		{
			c->Start();
		}
	}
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
	for (Runtime::GameObject* o : Runtime::EngineRuntime::GetHierarchy()->GetObjects())
	{
		o->Update();
		for (Runtime::Component* c : o->GetComponents())
		{	
			c->Update();
		}
	}
}


void GameLoop::Render()
{
	std::cout << "RENDER" << std::endl;

	//loop through each object, if it has a sprite renderer component on it render it, if not leave it
	Runtime::EngineRuntime::GetGraphics()->StartRender();

	Runtime::EngineRuntime::GetHierarchy()->RenderHierarchy(Runtime::EngineRuntime::GetHierarchy()->GetObjects());

	Runtime::EngineRuntime::GetGraphics()->FinishRender();
}

