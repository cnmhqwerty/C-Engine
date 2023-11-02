#pragma once
#include "EditShortcuts.h"

namespace Editor {

	class Preferences {
	
		char input;
		char storedInput;

	public:
		//Preferences();

		void DisplayPreferences();
		void TogglePreferences();

		//bool isOpen();

	private:
		//EditShortcuts editShortcuts;
	};

}