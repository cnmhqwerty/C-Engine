#pragma once
#include <string>

namespace Editor {

	class EditShortcuts {

		char input;
		char storedInput;

	public:
		void DisplayEditShortcuts();
		void UpdateValues(int optionID);

	private:

		void CreateRow(std::string name, int optionID, bool& ctrl, bool& shift, bool& alt, char character[1]);

		void EditFile();
			bool newCtrl = true, newShift, newAlt;
			char newChar[1];

			bool openCtrl = true, openShift, openAlt;
			char openChar[1];

			bool saveCtrl, saveShift, saveAlt;
			char saveChar[1];

			bool saveAsCtrl, saveAsShift, saveAsAlt;
			char saveAsChar[1];
		void EditEdit();
			bool undoCtrl, undoShift, undoAlt;
			char undoChar[1];

			bool redoCtrl, redoShift, redoAlt;
			char redoChar[1];

			bool selectAllCtrl, selectAllShift, selectAllAlt;
			char selectAllChar[1];

			bool deselectAllCtrl, deselectAllShift, deselectAllAlt;
			char deselectAllChar[1];

			bool cutCtrl, cutShift, cutAlt;
			char cutChar[1];

			bool copyCtrl, copyShift, copyAlt;
			char copyChar[1];

			bool pasteCtrl, pasteShift, pasteAlt;
			char pasteChar[1];
		void EditAssets();
		void EditSettings();
			bool preferencesCtrl, preferencesShift, preferencesAlt;
			char preferencesChar[1];

			bool projectSettingsCtrl, projectSettingsShift, projectSettingsAlt;
			char projectSettingsChar[1];
		void EditView();
		void EditHelp();
			bool helpCtrl, helpShift, helpAlt;
			char helpChar[1];

		void EditOther();
		
		void WriteToShortcuts(bool ctrl, bool shift, bool alt, char character[1], int otionID);
		void ResetToDefault(int optionID);
		void ResetAll();

		void BottomOptions();

	};

}