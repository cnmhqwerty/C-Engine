#pragma once
#include <array>
#include <unordered_map>
#include <memory>

struct SDL_ControllerDeviceEvent;
typedef struct _SDL_GameController SDL_GameController;

namespace Input
{
	class Joystick
	{
	public: 
		enum class Axis 
		{
			LeftStickHorizontal,
			LeftStickVertical,
			RightStickHorizontal,
			RightStickVertical,
			LeftTrigger,
			RightTrigger,
			count
		};
		enum class Button 
		{
			//This will need to be in the same order as added controller buttons in another .h 
			A,
			B,
			X,
			Y,
			Back,
			Guide,
			Start,
			LS,
			RS,
			LB,
			RB,
			DPAD_Up,
			DPAD_Down,
			DPAD_Left,
			DPAD_Right,
			count
		};
	public:
		static void OnJoystickConnected(SDL_ControllerDeviceEvent& e);
		static void OnJoystickDisconnected(SDL_ControllerDeviceEvent& e);
		static void Shutdown();
		static void Update();

		static bool GetButton(int joystickId, Button button);
		static bool GetButtonDown(int joystickId, Button button);
		static bool GetButtonUp(int joystickId, Button button);
		static float GetAxis(int joystickId, Axis axis);

	private:
		static int GetNextFreeIndex();

	private:
		struct Controller
		{
			int joystickIndex = -1;
			SDL_GameController* gc = nullptr;

			std::array<bool, (int)Button::count> buttons;
			std::array<bool, (int)Button::count> Lastbuttons;
			std::array<bool, (int)Button::count> buttonsDown;
			std::array<bool, (int)Button::count> buttonsUp;
			std::array<float, (int)Axis::count> axes;
			std::array<float, (int)Axis::count> Lastaxes;
		};

		static std::unordered_map<int, std::unique_ptr<Controller>> AvailableJoysticks;
	};

}

