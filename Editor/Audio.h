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
		void SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem);
		

	public:
		Audio(EditorUtil& values, EditVariables& inputBox);
		void ImportAudioFile(const std::wstring& filePath);
		virtual ~Audio();
	};
}