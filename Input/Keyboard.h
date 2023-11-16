#pragma once
#include <array>

namespace Input
{
	class Keyboard
	{
	public:
		static void Init();
		static void Update();

		

		static bool Button(int button);
		static bool ButtonDown(int button);
		static bool ButtonUp(int button);

	private:
		constexpr static const int ButtonCount = 101;

		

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