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
	class EditSliders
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

		EditSliders() : undoStack(nullptr), redoStack(nullptr) {};
		EditSliders(std::string name, Stack* undo, Stack* redo, int lowerBound, int upperBound)
		{
			undoStack = undo;
			redoStack = redo;

			max = upperBound;
			min = lowerBound;

			label = name;
		}

		void SlideSlider();
		int ReturnVal();
	};
}
