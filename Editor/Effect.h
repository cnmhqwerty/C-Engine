#pragma once
#include <iostream>

using namespace std;

namespace Editor
{
	class EditorUtil;
	class Effect
	{
	private:
		void SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem);


	public:
		Effect(EditorUtil& values);
		virtual ~Effect();
	};
}
