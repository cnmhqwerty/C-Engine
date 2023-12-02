#include "stdafx.h"
#include "GameLoop.h"
#include "GameObject.h"
#include "Component.h"
#include "ComponentLibrary.h"
#include<iostream>

Runtime::GameLoop::GameLoop() : m_timer(Timer()) {}

Runtime::GameLoop::~GameLoop() {}

void Runtime::GameLoop::RunLoop()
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

void Runtime::GameLoop::Start()
{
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

void Runtime::GameLoop::HandleEvents()
{
	// Loop stuff like:
	//  - Event system
	//      - Input
}


//add a fixedTime parameter to update  
void Runtime::GameLoop::Update(double const deltaTime)
{
	HandleEvents();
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


void Runtime::GameLoop::Render()
{
	//loop through each object, if it has a sprite renderer component on it render it, if not leave it
	Runtime::EngineRuntime::GetGraphics()->StartRender();

	Runtime::EngineRuntime::GetGraphics()->DrawSprite("../Graphics/Images/image1.png", 10, 10, 150, 150, 0.0f);

	Runtime::EngineRuntime::GetHierarchy()->RenderHierarchy();

	Runtime::EngineRuntime::GetGraphics()->FinishRender();
}

