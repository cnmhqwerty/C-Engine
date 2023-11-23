#pragma once
#include "EditVariables.h"
#include <iostream>

using namespace std;

namespace Editor
{
	class AudioValues;
	class EditVariables;
	class Audio
	{
	private:
		std::vector<std::wstring> contextMenuItems;
		std::wstring selectedAudioFile;
		void SetSelectedItem(const std::wstring& selectedItem);
		void ListFilesInFolder(const std::wstring& folderPath);


		
	public:
		Audio(AudioValues& values, EditVariables& inputBox);
		//void ListFilesInFolder(const std::wstring& folderPath);
		//void SetSelectedItem(const std::wstring& selectedItem);
		void ImportAudioFile(const std::wstring& filePath);

		virtual ~Audio();
	};
}