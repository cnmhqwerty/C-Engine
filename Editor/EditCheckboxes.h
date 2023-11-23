#pragma once
#include "Editor.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <string.h>

#include "Stack.h"
#include "Commands.h"

namespace Editor
{
	class EditCheckboxes
	{
		Stack* undoStack;
		Stack* redoStack;
		bool value;

		std::string label;

	public:

		EditCheckboxes() : undoStack(nullptr), redoStack(nullptr) {};
		EditCheckboxes(std::string name,Stack* undo, Stack* redo)
		{
			undoStack = undo;
			redoStack = redo;

			label = name;
		}

		void CheckBox();
		bool ReturnBool();
	};
}
