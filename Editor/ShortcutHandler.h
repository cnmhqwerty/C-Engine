#pragma once
#include <iostream>
#include "imgui.h"

namespace Editor {

	class ShortcutHandler {
	public:
		//ShortcutHandler();

		void ManageShortcuts();

	private:
		//ImGuiIO& io2;

		//Ctrl Shift Alt functions
		bool Ctrl();
		bool CtrlShift();
		bool CtrlShiftAlt();
		bool CtrlAlt();
		bool Alt();

		//Shortcuts by menu dropdown
		void SCHFile();
		void SCHEdit();
		void SCHAssets();
		void SCHSettings();
		void SCHView();
		void SCHHelp();
		void SCHOther();
	};

}