#pragma once
#include <array>

namespace Input
{
	class Keyboard
	{
	public:
		static void Init();
		static void Update();

		inline static int X() { return x; }
		inline static int Y() { return y; }

		static bool Button(int button);
		static bool ButtonDown(int button);
		static bool ButtonUp(int button);

	private:
		constexpr static const int ButtonCount = 5; //SDL supports 5 Mouse buttons

		static int x, lastX;
		static int y, lastY;

		static std::array<bool, ButtonCount> buttons;
		static std::array<bool, ButtonCount> buttonsDown;
		static std::array<bool, ButtonCount> buttonsUp;
	};
}

enum
{
	INPUT_KEYBOARD_W = 1,	
	INPUT_KEYBOARD_A = 2,
	INPUT_KEYBOARD_S = 3,
	INPUT_KEYBOARD_D = 4,
	
	

};