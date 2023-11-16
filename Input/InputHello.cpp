#include "stdafx.h"
#include <iostream>
#include "Mouse.h"	
#include "Keyboard.h"
#include "windows.h"
#include "Tester.h"

// placeholder file with a single function which says hello

namespace Input
{
	void InputHello()
	{
		std::cout << "hello from molly" << std::endl;
		std::cout << "hello from joe" << std::endl;
	}

	void InputMain() 
	{
		Tester::init();
		Mouse::Init();
		while (Tester::running) {
			Tester::loop();
			Tester::begin_render();
			Tester::end_render();
			
			std::cout << "x:" << Mouse::X() << "y:" << Mouse::Y() << std::endl;
				/*Mouse::Button(INPUT_MOUSE_LEFT),
				Mouse::Button(INPUT_MOUSE_MIDDLE),
				Mouse::Button(INPUT_MOUSE_RIGHT),
				Mouse::Button(INPUT_MOUSE_X1),
				Mouse::Button(INPUT_MOUSE_X2)) << std::endl;*/
				Keyboard::Button(INPUT_KEYBOARD_W),
			Mouse::Update();
		}
	}
}