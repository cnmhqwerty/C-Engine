#include "stdafx.h"
//
// HL 10/10/23
// main entry point: defines set by the configurations decide what is actually run
// this file should stay small, just a skeleton to manage the different entry points and no actual functionality
//
#include <iostream>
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

#include "Docking.h"

#include <Hierarchy.h>

//Editor::EditVariables editVar;

int main(int argc, char* argv[])
{

	std::cout << "hello, world\n my name Thomas The snacc engine\n Gis a quid";


#ifdef _ENGINE_TEST
	// engine test configuration

	//Audio::AudioMain();
	//UI::UIHello();
	Graphics::GraphicsHello();
	//Input::InputMain();
  
	// Runtime call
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
	Editor::RunDemo();
	Editor::Docking();
	Editor::PreDockTest();
	Editor::DefaultLayout();
	//Editor::SaveLayout(bool*p_open);
#endif

	return 0;

}