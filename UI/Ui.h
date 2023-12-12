#pragma once
#include <SDL_ttf.h>
// main header file for the UI library which exposes the API for the UI system
namespace UI
{
	void UIHello(); // placeholder

	class UI 
	{
		friend class UIComponent;
		bool dockSceneView;
		SDL_Window* Window = NULL;
		SDL_Renderer* Renderer = NULL;

		//sceneviewer
		SDL_Window* sceneViewerWindow = NULL;
		SDL_Renderer* sceneViewRenderer = NULL;

		const char* FontFilePath;
		void InitUI(SDL_Window* window, SDL_Renderer* renderer) {
			TTF_Init();
			Window = window;
			Renderer = renderer;
		}

	public:
		UI(SDL_Window* window, SDL_Renderer* renderer)
		{
			InitUI(window, renderer);
		}

		SDL_Renderer* GetRenderer() {
			return Renderer;
		}
	};
}

