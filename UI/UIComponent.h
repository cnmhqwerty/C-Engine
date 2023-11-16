#pragma once
#include "stdafx.h"
#include "../Runtime/Component.h"
#include "../Graphics/SDL2_Image/include/SDL_image.h"
namespace UI
{
	class UIComponent : Runtime::Component
	{
	private:
		SDL_Renderer* renderer;
	public:
		void Start(SDL_Renderer* Renderer);
		void Update();
	};
}