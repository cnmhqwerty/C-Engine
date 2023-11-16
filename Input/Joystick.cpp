#include "Joystick.h"
#include "SDL_log.h"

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
				std::fill(c->buttonsDown.begin(), c->buttonsDown.end(), false);
				std::fill(c->buttonsUp.begin(), c->buttonsUp.end(), false);
				std::fill(c->axes.begin(), c->axes.end(), 0.f);
				std::fill(c->Lastaxes.begin(), c->Lastaxes.end(), 0.f);

				int mapIndex = GetNextFreeIndex();
				
				AvailableJoysticks[mapIndex] = std::move(c);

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

			}
			
		}
	}

	bool Joystick::GetButton(int joystickId, Button button)
	{

	}

	bool Joystick::GetButtonDown(int joystickId, Button button)
	{

	}

	bool Joystick::GetButtonUp(int joystickId, Button button)
	{

	}

	float Joystick::GetAxis(int joystickId, Axis axis)
	{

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