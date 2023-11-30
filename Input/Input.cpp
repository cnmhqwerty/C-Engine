#include "stdafx.h"
#include <iostream>
#include "Mouse.h"	
#include "Keyboard.h"
#include "Joystick.h"
#include "windows.h"
#include "Tester.h"

// placeholder file with a single function which says hello

namespace Input
{
	void InputMain() 
	{
		Tester::init();
		Mouse::Init();
		Keyboard::Init();
		while (Tester::running) {
			Tester::loop();
			Tester::begin_render();
			Tester::end_render();
			
			//std::cout << "x:" << Mouse::X() << "y:" << Mouse::Y() << std::endl;
			
				/*Mouse::Button(INPUT_MOUSE_LEFT),
				Mouse::Button(INPUT_MOUSE_MIDDLE),
				Mouse::Button(INPUT_MOUSE_RIGHT),
				Mouse::Button(INPUT_MOUSE_X1),
				Mouse::Button(INPUT_MOUSE_X2)) << std::endl;*/


			Keyboard::Update();
			if ( Input::Keyboard::Button("up")) {
				std::cout << "up!" << std::endl;
			}
			
			Joystick::Update();
			if (Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftStickHorizontal))
			{
				std::cout << "A:" << Input::Joystick::GetButton(0, Input::Joystick::Button::A) << std::endl;
		
			}

			Joystick::Update();
			if (Input::Joystick::OnJoystickConnected)
			{
				std::cout << "This bish connected slayyy" << std::endl;
			}
			else if(Input::Joystick::OnJoystickDisconnected)
			{
				std::cout << "This bish disconnected slayyy" << std::endl;
			}
			/*"Left Stick X:" << Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftStickHorizontal)
			"B:" << Input::Joystick::GetButton(0, Input::Joystick::Button::B) <<
			"X:" << Input::Joystick::GetButton(0, Input::Joystick::Button::X) <<
			"Y:" << Input::Joystick::GetButton(0, Input::Joystick::Button::Y) <<*/
			
		}
	}
}