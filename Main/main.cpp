#include "stdafx.h"
//
// HL 10/10/23
// main entry point: defines set by the configurations decide what is actually run
// this file should stay small, just a skeleton to manage the different entry points and no actual functionality
//
#include <iostream>
#include <codecvt>

#include "audio.h"
#include "editor.h"
#include "graphics.h"
#include "input.h"
#include "physics.h"
#include "runtime.h"
#include "scripting.h"
#include "ui.h"
#include "docking.h"
#include "Commands.h"
#include "EditVariables.h"

#include "GameObject.h"
#include "Component.h"
#include "GameLoop.h"
#include "EngineRuntime.h"
#include "Serializer.h"

#include "Docking.h"

#include <Hierarchy.h>

//Editor::EditVariables editVar;

#include "Physics.h"

#include <random>

int main(int argc, char* argv[])
{

	std::cout << "hello, world\n my name Thomas The snacc engine\n Gis a quid";


#ifdef _ENGINE_TEST
	// engine test configuration
	
	//Audio::AudioMain();
	//UI::UIHello();
	//Graphics::GraphicsHello();
	//Input::InputMain();

	Physics::PhysicsManager *phys = new Physics::PhysicsManager();

	phys->Start();

	// make some physics components
	vector<Runtime::GameObject*> objList;


	Runtime::HierachyManager physTest;
	Runtime::GameObject* obj; 
	Runtime::TransformComponent* tr; 
	
	std::mt19937 rng;
	std::uniform_real_distribution<float> dist(0.0f, 1.0f);

#if 0
	for (int i = 0; i < 50; i++)
	{
		obj = physTest.AddObject();
		tr = obj->GetComponent<Runtime::TransformComponent>();
		tr->m_xPos = 800 * dist(rng); tr->m_yPos = 300.0f*dist(rng); tr->m_rotation = 360.0f*dist(rng);
		float size = 30.0f * dist(rng);
		obj->AddComponent(new Physics::Box2dComponent(size,size, true));
		obj->AddComponent(new Graphics::SpriteRenderComponent(Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", size*2, size*2));
	}
#endif

	// test duplicate object
	obj = physTest.AddObject();
	tr = obj->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 800 * dist(rng); tr->m_yPos = 300.0f * dist(rng); tr->m_rotation = 360.0f * dist(rng);
	float size = 30.0f * dist(rng);
	obj->AddComponent(new Physics::Box2dComponent(size, size, true));
	obj->AddComponent(new Graphics::SpriteRenderComponent(Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", size * 2, size * 2));

	obj = physTest.DuplicateObject(obj);
	tr = obj->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 800 * dist(rng); tr->m_yPos = 300.0f * dist(rng); tr->m_rotation = 360.0f * dist(rng);


	//objList.push_back(obj);
	/*
	obj = physTest.AddObject();
	tr = obj->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 380.0f; tr->m_yPos = 200.0f;
	obj->AddComponent(new Physics::Box2dComponent(20.0f, 20.0f, true));
	obj->AddComponent(new Graphics::SpriteRenderComponent(Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 40, 40));
	*/

	obj = physTest.AddObject();
	tr = obj->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 400.0f; tr->m_yPos = 500.0f;
	obj->AddComponent(new Physics::Box2dComponent(400.0f, 10.0f, false));
	obj->AddComponent(new Graphics::SpriteRenderComponent(Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 800, 20));
	//objList.push_back(obj);

#if 0
	for (auto o : objList)
		o->Start();
	while (1)
	{
		phys->Update();
		for (auto o : objList)
			o->Update();
		Runtime::TransformComponent* tr = objList[0]->GetComponent<Runtime::TransformComponent>();
		cout << tr->m_xPos << " " << tr->m_yPos << endl;
	}
#endif
	// Testing Game Loop
	wstring fileName = std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes("J-File.txt");
	Runtime::HierachyManager newHierarchy = Runtime::Serializer::DeserializeFile(fileName);
	// Set read file
#if 0
	Runtime::EngineRuntime::SetHierarchy(&newHierarchy);
#else
	Runtime::EngineRuntime::SetHierarchy(&physTest);
#endif
	// Loop game
	Runtime::GameLoop* gameLoop = new Runtime::GameLoop;
	gameLoop->RunLoop();

	//Runtime::RuntimeHello();
	//Graphics::GraphicsHello();
	//UI::UIHello();

#elif _ENGINE
	// engine configuration
	if (argc != 2)
	{
		cerr << "expecting hierarchy filename" << endl;
		exit(-1);
	}
	const char* hierarchyFile = argv[1];
#elif _EDITOR
	// editor configuration
	//editVar.SetupVariableInput();

	// Set graphics window to be hidden on start up
	Runtime::EngineRuntime::GetGraphics()->HideGraphicsWindow();

	// Editor
	Editor::RunDemo();
	Editor::Docking();
	Editor::PreDockTest();
	Editor::DefaultLayout();

	//Editor::SaveLayout(bool*p_open);
#endif
	return 0;
}
