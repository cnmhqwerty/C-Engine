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
//#include "input.h"
#include "physics.h"
#include "runtime.h"
#include "scripting.h"
#include "ui.h"

#include "GameObject.h"
#include "Component.h"


#include "docking.h"
#include "EditVariables.h"

Editor::EditVariables editVar;

//UH OH. STINKY. POOPY. FUNNY!!!!

int main(int argc, char* argv[])
{
	std::cout << "hello, world\n my name Thomas The Thnak Enghyne\n Gis a quid\n";

#ifdef _ENGINE_TEST
	// engine test configuration
	//Audio::AudioHello();
	//Input::InputHello();
	//Physics::PhysicsHello();
	//Runtime::RuntimeHello();
	//Scripting::ScriptingHello();
	//UI::UIHello();
	


	Runtime::GameObject test = Runtime::GameObject();
	Runtime::GameObject test1 = Runtime::GameObject();
	Runtime::GameObject test2 = Runtime::GameObject();
	//cout << "GameObject: " << test.name << endl;

	/*Runtime::GameObject testChild = Runtime::GameObject("child");
	cout << "GameObject: " << testChild.name << endl;*/

	//testChild.SetParent(&test);
	//cout << "Parent: " << testChild.GetParent()->name << endl;

	Runtime::TestComponent testComp = Runtime::TestComponent();

	test.AddComponent(&testComp);
	//cout << "Components owner: " << (test.GetComponent<Runtime::TestComponent>())->owner->name << endl;

	
	Graphics::GraphicsHello();
	
	
#elif _ENGINE
	// engine configuration
#elif _EDITOR
	// editor configuration
	editVar.SetupVariableInput();
	Editor::RunDemo();
	Editor::Docking();
#endif
}