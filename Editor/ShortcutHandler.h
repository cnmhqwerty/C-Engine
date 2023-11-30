#pragma once
#include <iostream>
#include "imgui.h"
#include "Preferences.h"

//---
#include "Stack.h"
#include "Commands.h"
//---

namespace Editor {

	class ShortcutHandler {
		Stack* undoStack;
		Stack* redoStack;

	public:
		ShortcutHandler() : undoStack(nullptr), redoStack(nullptr) {};
		ShortcutHandler(Stack* undo, Stack* redo);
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