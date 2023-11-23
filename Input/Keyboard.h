#pragma once
#include "stdafx.h"
#include <SDL.h>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include <map>
#include <cinttypes>
#include <string>
#include<array>
namespace Input
{
	class Keyboard

	{
	public:
		static void Init();
		static void Update();

		static bool Button(std::string button);
		static bool ButtonDown(std::string button);
		static bool ButtonUp(std::string button);
	private:
		constexpr static const int ButtonCountMax = 101;
		static std::array<bool, ButtonCountMax> buttons;
		static std::array<bool, ButtonCountMax> buttonsDown;
		static std::array<bool, ButtonCountMax> buttonsUp;
		uint8_t* keyStates;

		static std::map<std::string, SDL_Keycode> keyMap;
		static std::map<SDL_Keycode, std::string> reverseKeyMap;
		static std::map<SDL_Keycode, uint32_t> keyIndices;
		int32_t ConvertSDLCode(int32_t code)
		{			
			int32_t codeVal = (uint32_t)code;
			if (codeVal & (1 << 30))
			{
				codeVal &= ~(1 << 30);
				codeVal |= (1 << 16);
			}
			return codeVal;
		}
	
	
		Keyboard()
		{
			int numKeyTypes = ConvertSDLCode(SDL_KeyCode::SDLK_ENDCALL);
			keyStates = new uint8_t[numKeyTypes];
			for (int i = 0; i < numKeyTypes; i++)
				keyStates[i] = 0;

			// a simple key map, optional to use, maybe easier for scripts
			keyMap["left"] = SDLK_LEFT;	//	ConvertSDLCode(SDLK_LEFT);
			keyMap["right"] = SDLK_RIGHT;	//	ConvertSDLCode(SDLK_RIGHT);
			keyMap["up"] = SDLK_UP;	//	ConvertSDLCode(SDLK_UP);
			keyMap["down"] = SDLK_DOWN;	//	ConvertSDLCode(SDLK_DOWN);
			keyMap["a"] = SDLK_a;	//	ConvertSDLCode(SDLK_a);
			keyMap["b"] = SDLK_b;	//	ConvertSDLCode(SDLK_b);
			keyMap["c"] = SDLK_c;	//	ConvertSDLCode(SDLK_c);
			keyMap["d"] = SDLK_d;	//	ConvertSDLCode(SDLK_d);
			keyMap["e"] = SDLK_e;	//	ConvertSDLCode(SDLK_e);
			keyMap["f"] = SDLK_f;	//	ConvertSDLCode(SDLK_f);
			keyMap["g"] = SDLK_g;	//	ConvertSDLCode(SDLK_g);
			keyMap["h"] = SDLK_h;	//	ConvertSDLCode(SDLK_h);
			keyMap["i"] = SDLK_i;	//	ConvertSDLCode(SDLK_i);
			keyMap["j"] = SDLK_j;	//	ConvertSDLCode(SDLK_j);
			keyMap["k"] = SDLK_k;	//	ConvertSDLCode(SDLK_k);
			keyMap["l"] = SDLK_l;	//	ConvertSDLCode(SDLK_l);
			keyMap["m"] = SDLK_m;	//	ConvertSDLCode(SDLK_m);
			keyMap["n"] = SDLK_n;	//	ConvertSDLCode(SDLK_n);
			keyMap["o"] = SDLK_o;	//	ConvertSDLCode(SDLK_o);
			keyMap["p"] = SDLK_p;	//	ConvertSDLCode(SDLK_p);
			keyMap["q"] = SDLK_q;	//	ConvertSDLCode(SDLK_q);
			keyMap["r"] = SDLK_r;	//	ConvertSDLCode(SDLK_r);
			keyMap["s"] = SDLK_s;	//	ConvertSDLCode(SDLK_s);
			keyMap["t"] = SDLK_t;	//	ConvertSDLCode(SDLK_t);
			keyMap["u"] = SDLK_u;	//	ConvertSDLCode(SDLK_u);
			keyMap["v"] = SDLK_v;	//	ConvertSDLCode(SDLK_v);
			keyMap["w"] = SDLK_w;	//	ConvertSDLCode(SDLK_w);
			keyMap["x"] = SDLK_x;	//	ConvertSDLCode(SDLK_x);
			keyMap["y"] = SDLK_y;	//	ConvertSDLCode(SDLK_y);
			keyMap["z"] = SDLK_z;	//	ConvertSDLCode(SDLK_z);
			keyMap["0"] = SDLK_0;	//	ConvertSDLCode(SDLK_0);
			keyMap["1"] = SDLK_1;	//	ConvertSDLCode(SDLK_1);
			keyMap["2"] = SDLK_2;	//	ConvertSDLCode(SDLK_2);
			keyMap["3"] = SDLK_3;	//	ConvertSDLCode(SDLK_3);
			keyMap["4"] = SDLK_4;	//	ConvertSDLCode(SDLK_4);
			keyMap["5"] = SDLK_5;	//	ConvertSDLCode(SDLK_5);
			keyMap["6"] = SDLK_6;	//	ConvertSDLCode(SDLK_6);
			keyMap["7"] = SDLK_7;	//	ConvertSDLCode(SDLK_7);
			keyMap["8"] = SDLK_8;	//	ConvertSDLCode(SDLK_8);
			keyMap["9"] = SDLK_9;	//	ConvertSDLCode(SDLK_9);
			uint32_t index = 0;
			for (auto v : keyMap)
			{
				reverseKeyMap[v.second] = v.first;
				keyIndices[v.second] = index++;
 			}
		}

		bool IsKeyDown(SDL_Keycode key)
		{
			return keyStates[ConvertSDLCode(key)];
		}

		bool IsKeyDown(const std::string& name)
		{
			if (keyMap.find(name) == keyMap.end())
				return 0;
			return keyStates[keyMap[name]];
		}

		void UpdateInput()
		{
			SDL_Event e;
			while (SDL_PollEvent(&e) != 0)
			{
				if (e.type == SDL_KEYDOWN)
					keyStates[ConvertSDLCode(e.key.keysym.sym)] = 1;
				else if (e.type == SDL_KEYUP)
					keyStates[ConvertSDLCode(e.key.keysym.sym)] = 0;
			}
		}
	};
}

