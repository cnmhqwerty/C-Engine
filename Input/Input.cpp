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
		SDL_Event e;
		while (SDL_PollEvent(&e))
		{
			switch (e.type)
			{
			case SDL_CONTROLLERDEVICEADDED:
				Joystick::OnJoystickConnected(e.cdevice);
				break;

			case SDL_CONTROLLERDEVICEREMOVED:
				Joystick::OnJoystickDisconnected(e.cdevice);
				break;

			default:
				break;
			}


		}
		while (Tester::running) {
			Tester::loop();
			Tester::begin_render();
			Tester::end_render();
			
			//Mouse::Update();
			//Keyboard::Update();
			//Joystick::Update();


			//std::cout << "x:" << Mouse::X() << "y:" << Mouse::Y() << std::endl;
			
				/*Mouse::Button(INPUT_MOUSE_LEFT),
				Mouse::Button(INPUT_MOUSE_MIDDLE),
				Mouse::Button(INPUT_MOUSE_RIGHT),
				Mouse::Button(INPUT_MOUSE_X1),
				Mouse::Button(INPUT_MOUSE_X2)) << std::endl;*/


			/*Keyboard::Update();
			if ( Input::Keyboard::Button("up")) {
				std::cout << "up!" << std::endl;
			}
			*/
			Joystick::Update();
			
			std::cout << "Joystick left:" << Joystick::GetAxis(0,Joystick::Axis::LeftStickHorizontal) << "A:" << Joystick::GetButton(0, Joystick::Button::A) << "B:" << Joystick::GetButton(0, Joystick::Button::B) << "X" << Joystick::GetButton(0, Joystick::Button::X) << "Y" << Joystick::GetButton(0, Joystick::Button::Y) <<std::endl;
			/*Joystick::Update();
			if (Input::Joystick::OnJoystickConnected)
			{
				std::cout << "This bish connected slayyy" << std::endl;
			}
			else if(Input::Joystick::OnJoystickDisconnected)
			{
				std::cout << "This bish disconnected slayyy" << std::endl;
			}*/
			/*"Left Stick X:" << Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftStickHorizontal)
			"B:" << Input::Joystick::GetButton(0, Input::Joystick::Button::B) <<
			"X:" << Input::Joystick::GetButton(0, Input::Joystick::Button::X) <<
			"Y:" << Input::Joystick::GetButton(0, Input::Joystick::Button::Y) <<*/
			
		}
	}
}