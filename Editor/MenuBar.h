#pragma once
namespace Editor {

	class MenuBar {
	public:
		void RenderMenuBar();

	private:
		void FileDropdown();
		void EditDropdown();
		void AssetsDropdown();
		void SettingsDropdown();
		void ViewDropdown();
		void HelpDropdown();
	};
	
}