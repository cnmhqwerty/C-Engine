#pragma once
#include <array>
#include <unordered_map>
#include <memory>
#include "SDL_joystick.h"

struct _SDL_GameController;
typedef struct _SDL_GameController SDL_GameController;

namespace Input
{
	class GameController
	{
	private:
		typedef struct SDL_GameControllerButtonBind
		{
			SDL_GameControllerBindType bindType;
			union
			{
				int button;
				int axis;
				struct {
					int hat;
					int hat_mask;
				} hat;
			} value;

		} SDL_GameControllerButtonBind;

	public:
		static void Init();
		static void Update();

		inline static int LX() { return lx; }
		inline static int LY() { return ly; }
		inline static int RX() { return rx; }
		inline static int RY() { return ry; }

		static bool Button(int button);
		static bool ButtonDown(int button);
		static bool ButtonUp(int button);

	private:
		constexpr static const int ButtonCount = 23;

		static int lx, lastLX;
		static int ly, lastLY;
		static int rx, lastRX;
		static int ry, lastRY;

		static std::array<bool, ButtonCount> buttons;
		static std::array<bool, ButtonCount> buttonsDown;
		static std::array<bool, ButtonCount> buttonsUp;

	};

		static std::unordered_map<int, std::unique_ptr<GameController>> AvailableJoysticks;
};

	typedef enum
	{
		SDL_CONTROLLER_TYPE_UNKNOWN = 0,
		SDL_CONTROLLER_TYPE_XBOX360,
		SDL_CONTROLLER_TYPE_XBOXONE,
		SDL_CONTROLLER_TYPE_PS3,
		SDL_CONTROLLER_TYPE_PS4,
		SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO,
		SDL_CONTROLLER_TYPE_VIRTUAL,
		SDL_CONTROLLER_TYPE_PS5,
		SDL_CONTROLLER_TYPE_AMAZON_LUNA,
		SDL_CONTROLLER_TYPE_GOOGLE_STADIA,
		SDL_CONTROLLER_TYPE_NVIDIA_SHIELD,
		SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT,
		SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT,
		SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR
	} SDL_GameControllerType;

	typedef enum
	{
		SDL_CONTROLLER_BINDTYPE_NONE = 0,
		SDL_CONTROLLER_BINDTYPE_BUTTON,
		SDL_CONTROLLER_BINDTYPE_AXIS,
		SDL_CONTROLLER_BINDTYPE_HAT
	} SDL_GameControllerBindType;

	typedef enum
	{
		SDL_CONTROLLER_BUTTON_INVALID = -1,
		SDL_CONTROLLER_BUTTON_A,
		SDL_CONTROLLER_BUTTON_B,
		SDL_CONTROLLER_BUTTON_X,
		SDL_CONTROLLER_BUTTON_Y,
		SDL_CONTROLLER_BUTTON_BACK,
		SDL_CONTROLLER_BUTTON_GUIDE,
		SDL_CONTROLLER_BUTTON_START,
		SDL_CONTROLLER_BUTTON_LEFTSTICK,
		SDL_CONTROLLER_BUTTON_RIGHTSTICK,
		SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
		SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
		SDL_CONTROLLER_BUTTON_DPAD_UP,
		SDL_CONTROLLER_BUTTON_DPAD_DOWN,
		SDL_CONTROLLER_BUTTON_DPAD_LEFT,
		SDL_CONTROLLER_BUTTON_DPAD_RIGHT,
		SDL_CONTROLLER_BUTTON_MISC1,    /* Xbox Series X share button, PS5 microphone button, Nintendo Switch Pro capture button, Amazon Luna microphone button */
		SDL_CONTROLLER_BUTTON_PADDLE1,  /* Xbox Elite paddle P1 (upper left, facing the back) */
		SDL_CONTROLLER_BUTTON_PADDLE2,  /* Xbox Elite paddle P3 (upper right, facing the back) */
		SDL_CONTROLLER_BUTTON_PADDLE3,  /* Xbox Elite paddle P2 (lower left, facing the back) */
		SDL_CONTROLLER_BUTTON_PADDLE4,  /* Xbox Elite paddle P4 (lower right, facing the back) */
		SDL_CONTROLLER_BUTTON_TOUCHPAD, /* PS4/PS5 touchpad button */
		SDL_CONTROLLER_BUTTON_MAX
	} SDL_GameControllerButton;
