#include "stdafx.h"
//
// HL 10/10/23
// main entry point: defines set by the configurations decide what is actually run
// this file should stay small, just a skeleton to manage the different entry points and no actual functionality
//
#include <iostream>
#include <codecvt>
#define SDL_MAIN_HANDLED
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
#include "SceneWindowManager.h"

#include "GameObject.h"
#include "Component.h"
#include "GameLoop.h"
#include "EngineRuntime.h"
#include "Serializer.h"

#include "Docking.h"
#include "SoundManager.h"

#include <Hierarchy.h>

//Editor::EditVariables editVar;

#include "Physics.h"
#include "Scripting.h"
#include <random>

Runtime::HierachyManager* TankGameScene()
{
	Runtime::HierachyManager* ph = new Runtime::HierachyManager();
	Runtime::GameObject* pObjTankBody = ph->AddObject();
	Runtime::GameObject* pObjTankTurret = ph->CreateObject();

	// tank
	pObjTankBody->AddComponent(new Graphics::SpriteRenderComponent(pObjTankBody->GetID(), Runtime::EngineRuntime::GetGraphics(),"assets/images/tank_base.png", 80, 80));
	pObjTankBody->AddComponent(new Scripting::ScriptComponent("assets/scripts/TankScript.lua"));
	pObjTankTurret->AddComponent(new Graphics::SpriteRenderComponent(pObjTankTurret->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/tank_turret.png", 80, 80));
	pObjTankBody->AddChild(pObjTankTurret);
	Runtime::TransformComponent* tr = pObjTankBody->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 400.0f;
	tr->m_yPos = 300.0f;
	
	// bullet
	Runtime::GameObject* pBulletPrototype = ph->AddObject();
	pBulletPrototype->ChangeName("bullet_prefab");
	pBulletPrototype->AddComponent(new Graphics::SpriteRenderComponent(pBulletPrototype->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 16, 16));
	pBulletPrototype->AddComponent(new Physics::Box2dComponent(pBulletPrototype->GetID(), 8, 8, true));
	// put it off screen
	tr = pBulletPrototype->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 1000.0f;
	tr->m_yPos = 1000.0f;

	//walls
	Runtime::GameObject* wall;
	wall = ph->AddObject();
	wall->AddComponent(new Graphics::SpriteRenderComponent(wall->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 20, 600));
	tr = wall->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 10; tr->m_yPos = 300;
	wall->AddComponent(new Physics::Box2dComponent(wall->GetID(), 10, 300, false));

	wall = ph->AddObject();
	wall->AddComponent(new Graphics::SpriteRenderComponent(wall->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 800, 20));
	tr = wall->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 400; tr->m_yPos = 10;
	wall->AddComponent(new Physics::Box2dComponent(wall->GetID(), 400, 10, false));

	wall = ph->AddObject();
	wall->AddComponent(new Graphics::SpriteRenderComponent(wall->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 20, 600));
	tr = wall->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 790; tr->m_yPos = 300;
	wall->AddComponent(new Physics::Box2dComponent(wall->GetID(), 10, 300, false));

	wall = ph->AddObject();
	wall->AddComponent(new Graphics::SpriteRenderComponent(wall->GetID(), Runtime::EngineRuntime::GetGraphics(), "assets/images/test512.png", 800, 20));
	tr = wall->GetComponent<Runtime::TransformComponent>();
	tr->m_xPos = 400; tr->m_yPos = 590;
	wall->AddComponent(new Physics::Box2dComponent(wall->GetID(), 400, 10, false));

	// try to add a sound
	Runtime::GameObject* sound = ph->AddObject();
	sound->ChangeName("gunshot_sound");
	sound->AddComponent(new Audio::EffectComponent(SoundManager::Instance(), "assets/sounds/gun-gunshot-01.wav", false, false));

	return ph;
}


int main(int argc, char* argv[])
{

	Scripting::InitScripting();


#ifdef _ENGINE_TEST
	// engine test configuration
	
	//Audio::AudioMain();
	//UI::UIHello();
	//Graphics::GraphicsHello();
	//Input::InputMain();

	// Testing Game Loop
	//wstring fileName = std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes("J-File.txt");
	//Runtime::HierachyManager newHierarchy = Runtime::Serializer::DeserializeFile(fileName);
	// Set read file
	//Runtime::EngineRuntime::SetHierarchy(&newHierarchy);

#if 1
	// *the* TTE Demo
	Runtime::HierachyManager* ph = TankGameScene();
	Runtime::EngineRuntime::SetHierarchy(ph);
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

	// Set editor game loop
	Editor::SceneWindowManager::OnEditorLoadUp();

	// Editor
	Editor::RunDemo();
	Editor::Docking();
	Editor::PreDockTest();
	Editor::DefaultLayout();

	//Editor::SaveLayout(bool*p_open);
#endif
	return 0;
}
