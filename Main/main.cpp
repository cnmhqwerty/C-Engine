#include "stdafx.h"
//
// HL 10/10/23
// main entry point: defines set by the configurations decide what is actually run
// this file should stay small, just a skeleton to manage the different entry points and no actual functionality
//
#include <iostream>
//#include "audio.h"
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



#include "Docking.h"

#include <Hierarchy.h>
#include "HierachyManager.h"
#include "input.h"
//Editor::EditVariables editVar;

int main(int argc, char* argv[])
{

	std::cout << "hello, world\n my name Thomas The snacc engine\n Gis a quid";

#ifdef _ENGINE_TEST
	// engine test configuration

	Graphics::Graphics* graphics = new Graphics::Graphics(1024, 768);
	// create a hierarchy
	Runtime::HierachyManager* scene = new Runtime::HierachyManager();
	// input manager
	Input::Input* inp = new Input::Input();
	// initialize scriping
	Scripting::InitScripting(scene, inp);
	// create an object
	scene->AddObject("testObject"); // maybe this could return a pointer to the object to save having to find it immediately afterwards?
	// add a script to it
	Runtime::GameObject* obj = scene->FindObject("testObject");
	obj->AddComponent(new Scripting::ScriptComponent("../assets/scripts/test.lua"));
	obj->AddComponent(new Graphics::SpriteComponent(graphics,"../assets/textures/test.png",64,64));
	// need to call Start on all components after adding to hierarchy
	obj->Start();


	// now something like a game loop
	while (1)
	{
		inp->UpdateInput();
		scene->Update(1.0 / 60.0);
		if (inp->IsKeyDown(SDLK_ESCAPE))
			break;
		// render the scene
		graphics->StartRender();
		scene->DrawSprites();
		graphics->FinishRender();
	}
	graphics->QuitWIndow();




	//Audio::AudioMain();
	//UI::UIHello();
	//Graphics::GraphicsHello();
	//Input::InputMain();
  
	// Runtime call
	Runtime::RuntimeHello();

#elif _ENGINE
	// engine configuration


#elif _EDITOR
	// editor configuration
	//editVar.SetupVariableInput();
	Editor::RunDemo();
	Editor::Docking();
	Editor::PreDockTest();
	Editor::DefaultLayout();
	//Editor::SaveLayout(bool*p_open);
#endif

	return 0;

}