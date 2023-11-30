#pragma once
#include "EditVariables.h"

#include <iostream>

using namespace std;

namespace Editor
{
	class EditorUtil;
	class Audio
	{
	private:
		void SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem);
		

	public:
		Audio(EditorUtil& values);
		virtual ~Audio();
	};
}