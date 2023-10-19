#pragma once
namespace Editor {

	class Shortcuts {
	public:
		void ManageShortcuts();

	private:
		void SCHandlerFile();
		void SCHandlerEdit();
		void SCHandlerAssets();
		void SCHandlerSettings();
		void SCHandlerView();
		void SCHandlerHelp();
		void SCHandlerOther();
	};

}