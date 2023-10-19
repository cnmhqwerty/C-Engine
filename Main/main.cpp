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
#include <SDL3/SDL_main.h> // HL - SDL needs this include in the same file as main - needd to find out why as this is not nice.

int main(int argc, char* argv[])
{
	std::cout << "hello, world\n my name Thomas The Tank Engine\n Gis a quid";
	Audio::AudioHello();
	Graphics::GraphicsHello();
	Input::InputHello();
	Physics::PhysicsHello();
	Runtime::RuntimeHello();
	Scripting::ScriptingHello();
	UI::UIHello();

#ifdef _ENGINE_TEST
	// engine test configuration
#elif _ENGINE
	// engine configuration
#elif _EDITOR
	// editor configuration
	Editor::SetupVariableInput();
	Editor::RunDemo();
#endif
	return 0;
}