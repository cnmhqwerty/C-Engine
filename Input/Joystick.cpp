#include "Joystick.h"
#include "SDL_log.h"
#include <iostream>
#include <algorithm>

#include "SDL_events.h"
#include "SDL_gamecontroller.h"

namespace Input
{
	std::unordered_map<int, std::unique_ptr<Joystick::Controller>> Joystick::AvailableJoysticks;

	void Joystick::OnJoystickConnected(SDL_ControllerDeviceEvent& e) 
	{
		int deviceIndex = e.which;
		if ( SDL_IsGameController(deviceIndex))
		{
			auto c = std::make_unique<Controller>();
			c->gc = SDL_GameControllerOpen(deviceIndex);
			if (c->gc)
			{
				c->joystickIndex = deviceIndex;
				std::fill(c->buttons.begin(), c->buttons.end(), false);
				std::fill(c->Lastbuttons.begin(), c->Lastbuttons.end(), false);
				std::fill(c->axes.begin(), c->axes.end(), 0.f);
				std::fill(c->Lastaxes.begin(), c->Lastaxes.end(), 0.f);
				
				int mapIndex = GetNextFreeIndex();
				std::cout << "this bish connected, slayyy" << mapIndex << "," << deviceIndex << std::endl;
				AvailableJoysticks[mapIndex] = std::move(c);

			}
			else 
			{
				std::cout << "error with controller device index " << deviceIndex << std::endl;

			}
		}
	}

	void Joystick::OnJoystickDisconnected(SDL_ControllerDeviceEvent& e)
	{
		int deviceIndex = e.which;
		for (auto it=AvailableJoysticks.begin();it != AvailableJoysticks.end();it++)
		{
			Controller* c = it->second.get();
			if (c->joystickIndex==deviceIndex)
			{
				std::cout << "Controller disconeccted:" << deviceIndex << std::endl;
				SDL_GameControllerClose(c->gc);
				AvailableJoysticks.erase(it);
				break;
			}
		}
	}

	void Joystick::Shutdown() 
	{
		for (auto it = AvailableJoysticks.begin(); it != AvailableJoysticks.end();)
		{
			Controller* c = it->second.get();
			SDL_GameControllerClose(c->gc);
			it=AvailableJoysticks.erase(it);
		}
	}

	void Joystick::Update()
	{
		for (auto it = AvailableJoysticks.begin(); it != AvailableJoysticks.end();it++)
		{
			Controller* c = it->second.get();
			if (c && c->gc)
			{
				c->Lastbuttons = c->buttons;
				c->Lastaxes = c->axes;

				for (unsigned int i=0; i< static_cast<int>(Button::count);i++)
				{
					c->buttons[i] = SDL_GameControllerGetButton(c->gc,static_cast<SDL_GameControllerButton>(i));
				}
				for (unsigned int i = 0; i < static_cast<int>(Axis::count); i++)
				{
					c->axes[i] = SDL_GameControllerGetAxis(c->gc, static_cast<SDL_GameControllerAxis>(i));
				}
			}
			
		}
	}

	bool Joystick::GetButton(int joystickId, Button button)
	{
		auto it = AvailableJoysticks.find(joystickId);
		if (it != AvailableJoysticks.end()) 
		{
			return it->second->buttons[static_cast<int>(button)];
		}
		return false;
	}

	bool Joystick::GetButtonDown(int joystickId, Button button)
	{
		auto it = AvailableJoysticks.find(joystickId);
		if (it != AvailableJoysticks.end())
		{
			return it->second->buttons[static_cast<int>(button)] && !it->second->Lastbuttons[static_cast<int>(button)];
		}
		return false;
	}

	bool Joystick::GetButtonUp(int joystickId, Button button)
	{
		auto it = AvailableJoysticks.find(joystickId);
		if (it != AvailableJoysticks.end())
		{
			return it->second->buttons[static_cast<int>(button)] && it->second->Lastbuttons[static_cast<int>(button)];
		}
		return false;
	}

	float Joystick::GetAxis(int joystickId, Axis axis)
	{
		auto it = AvailableJoysticks.find(joystickId);
		if (it != AvailableJoysticks.end())
		{
			return it->second->axes[static_cast<int>(axis)];
		}
		return 0.f;
	}

	int Joystick::GetNextFreeIndex() 
	{
		int ret = -1;
		for (int i=0;i<SDL_NumJoysticks();i++)
		{
			if (AvailableJoysticks.count(i) == 0)
			{
				ret = i;
				break;
			}
			return ret;
		}
	}

}