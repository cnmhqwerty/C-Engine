#pragma once
#include "EditVariables.h"
#include <iostream>

using namespace std;

namespace Editor
{
	class EditorUtil;
	class EditVariables;
	class Audio
	{
	private:
		std::vector<std::wstring> contextMenuItems;
		void SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem);
		void ListFilesInFolder(const std::wstring& folderPath);


		
	public:
		Audio(EditorUtil& values, EditVariables& inputBox);
		//void ListFilesInFolder(const std::wstring& folderPath);
		//void SetSelectedItem(const std::wstring& selectedItem);
		void ImportAudioFile(const std::wstring& filePath);

		virtual ~Audio();
	};
}