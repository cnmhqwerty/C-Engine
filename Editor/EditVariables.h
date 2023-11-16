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
	class EditVariables
	{
		 const static int MAX_SIZE=20;

		 char input[MAX_SIZE];
		 char storedInput[MAX_SIZE];

		std::string labName;

		Stack* undoStack;
		Stack* redoStack;

	public:

		EditVariables() : undoStack(nullptr), redoStack(nullptr) {};
		EditVariables(std::string name,Stack *undo,Stack *redo)
		{
			input[0] = 0;
			strcpy_s(storedInput, "0");
			labName = name;

			undoStack = undo;
			redoStack = redo;
		}

		void InputVar();
		int ReturnInt();
		std::string ReturnString();
		float ReturnFloat();
	};
}
