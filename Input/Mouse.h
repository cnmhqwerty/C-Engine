#pragma once
#include <array>

/*namespace Input
{
	class Mouse 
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
	INPUT_MOUSE_FIRST = 1,
	INPUT_MOUSE_LEFT = INPUT_MOUSE_FIRST,
	INPUT_MOUSE_MIDDLE = 2,
	INPUT_MOUSE_RIGHT = 3,
	INPUT_MOUSE_X1 = 4,
	INPUT_MOUSE_X2 = 5,
	INPUT_MOUSE_LAST = 5

};


