#pragma once
#include "Preferences.h"
#include "Layout.h"

namespace Editor {

	class MenuBar {
	public:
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
		std::string SetShortcutText(int optionID);
	};

}