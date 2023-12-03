#pragma once

#include "../Runtime/GameLoop.h"

namespace Editor {
	class GameWindow {

		Runtime::GameLoop* m_activeLoop;
		bool m_windowOpen;
	public:
		GameWindow();
		~GameWindow();

		void OpenWindow();
		void CloseWindow();
	};
}