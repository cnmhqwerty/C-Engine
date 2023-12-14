#include "stdafx.h"
#include "GameLoop.h"
#include "GameObject.h"
#include "Component.h"
#include "ComponentLibrary.h"
#include "keyboard.h"
#include "scripting.h"

#include "joystick.h"

#include "EngineRuntime.h"
#include <iostream>


Runtime::GameLoop::GameLoop() : m_timer(Timer()), m_pausedLoop(false), m_exitLoop(false), m_isSceneViewer(false) {}

Runtime::GameLoop::GameLoop(bool sceneViewer) : m_timer(Timer()), m_isSceneViewer(sceneViewer), m_exitLoop(false), m_pausedLoop(false)
{
}

Runtime::GameLoop::~GameLoop()
{
}

void Runtime::GameLoop::RunLoop()
{
	m_timer.Reset();
	double previousTime = m_timer.Elapsed() * 1000.0;
	double lag = 0.0f;
	Start();

	// Check game loop is part of editor
	if (m_isSceneViewer) {
		// Editor game loop - Runs Render
		while (true) {
			EditorRender();
			Sleep(100); // improves stability until we get synchronization done properly
		}
		return;
	}

	// Main game loop - Runs Render, update, start, etc...
	while (true)
	{
		// Check to stop game loop
		if (m_exitLoop) { break; }

		// Check to pause game loop (Not fully implemented)
		if (m_pausedLoop) { return; }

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

void Runtime::GameLoop::PauseLoop()
{
	m_pausedLoop = true;
}

void Runtime::GameLoop::UnpauseLoop()
{
	m_pausedLoop = false;
}

void Runtime::GameLoop::ExitLoop()
{
	m_exitLoop = true;
}

void Runtime::GameLoop::Start()
{
	// physics manager has a start method
	Runtime::EngineRuntime::GetPhysics()->Start();
	// initalize input
	Input::Keyboard::Init();
	//loop through object and components and run start
	for (Runtime::GameObject* o : Runtime::EngineRuntime::GetHierarchy()->GetObjects())
	{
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
	// physics update
	Runtime::EngineRuntime::GetPhysics()->Update();
	// keyboard input update - this is the only place that processes SDL events, which is needed for the window to behave properly
	Input::Keyboard::Update();
	Input::Joystick::Update();
	//loop through all the objects and update them and all its components excluding the sprite renderer
	// HL - changed this loop to a regular indexed for loop
	// if an an object is spawned in the middle of the update (e.g. a script spawns an object), then push_back is
	// called on the object list, which invalidates iterators.
	for (int i = 0; i < Runtime::EngineRuntime::GetHierarchy()->GetObjects().size(); i++)
	{
		Runtime::EngineRuntime::GetHierarchy()->GetObjects()[i]->Update();
	}

	// Call events
	HandleEvents();
}

void Runtime::GameLoop::Render()
{
	//loop through each object, if it has a sprite renderer component on it render it, if not leave it
	Runtime::EngineRuntime::GetGraphics()->StartRender();
	Runtime::EngineRuntime::GetHierarchy()->RenderHierarchy();
	Runtime::EngineRuntime::GetGraphics()->FinishRender();
}

void Runtime::GameLoop::EditorRender()
{
	// Update transform components - Needs improving as it isn't very efficient
	for (int i = 0; i < Runtime::EngineRuntime::GetHierarchy()->GetObjects().size(); i++)
	{
		TransformComponent* transformComp = Runtime::EngineRuntime::GetHierarchy()->GetObjects()[i]->GetComponent<TransformComponent>();
		if (transformComp != nullptr) {
			transformComp->Update();
		}
	}
	//loop through each object, if it has a sprite renderer component on it render it, if not leave it
	Runtime::EngineRuntime::GetGraphics()->StartRender();
	Runtime::EngineRuntime::GetHierarchy()->RenderHierarchy();
	Runtime::EngineRuntime::GetGraphics()->FinishRender();
}
