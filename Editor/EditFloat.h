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
	class EditFloat
	{
		Stack* undoStack;
		Stack* redoStack;

		int max;
		int min;

		int input = 0;
		int storedInput = 0;

		std::string label;

		bool store = true;

	public:

		EditFloat() : undoStack(nullptr), redoStack(nullptr) {};
		EditFloat(std::string name, Stack* undo, Stack* redo, int lowerBound, int upperBound)
		{
			undoStack = undo;
			redoStack = redo;

			max = upperBound;
			min = lowerBound;

			label = name;
		}

		void Edit();
	};
}
