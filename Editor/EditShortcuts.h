#pragma once
namespace Editor {

	class EditShortcuts {

		char input;
		char storedInput;

	public:
		void DisplayEditShortcuts();

	private:
		void EditFile();
			bool newCtrl, newShift, newAlt;
			char newChar = 'n';

			bool openCtrl, openShift, openAlt;
			char openChar;

			bool saveCtrl, saveShift, saveAlt;
			char saveChar;

			bool saveAsCtrl, saveAsShift, saveAsAlt;
			char saveAsChar;

		void EditEdit();
		void EditAssets();
		void EditSettings();
		void EditView();
		void EditHelp();
		void EditOther();
		void WriteToShortcuts(bool ctrl, bool shift, bool alt, char character, int otionID);
	};

}