#pragma once
#include "Preferences.h"
#include "Layout.h"
#include "Stack.h"
#include "Commands.h"

namespace Editor {

	class MenuBar {
	public:

		Stack* undoStack;
		Stack* redoStack;

		MenuBar() : undoStack(nullptr), redoStack(nullptr) {};
		MenuBar(Stack* undo, Stack* redo) : undoStack(undo), redoStack(redo) {};

		void RenderMenuBar();

	private:
		Preferences preferences;
		Layout layout;

		void FileDropdown();
		void EditDropdown();
		void AssetsDropdown();
		void SettingsDropdown();
		void ViewDropdown();
		void HelpDropdown();
		void PlayDropdown();
		std::string SetShortcutText(int optionID);
	};

}