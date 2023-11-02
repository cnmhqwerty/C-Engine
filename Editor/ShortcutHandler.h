#pragma once
#include <iostream>
#include "imgui.h"
#include "Preferences.h"
namespace Editor {

	class ShortcutHandler {
	public:
		ShortcutHandler();
		bool CheckShortcut(int optionID);
		void ManageShortcuts();

	private:

		Preferences preferences;
		//ImGuiIO io2;

		//Ctrl Shift Alt functions
		bool Ctrl();
		bool CtrlShift();
		bool CtrlShiftAlt();
		bool CtrlAlt();
		bool Shift();
		bool ShiftAlt();
		bool Alt();

		//Shortcuts by menu dropdown
		void SCHFile();
		void SCHEdit();
		void SCHAssets();
		void SCHSettings();
		void SCHView();
		void SCHHelp();
		void SCHOther();

		bool getSavedShortcut(int optionID);
		bool keyCharPressed(char keyChar);
		//ImGuiKey GetKeyCode(char character);
	};

}