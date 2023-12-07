#include "Commands.h"
#include "Stack.h"
using namespace Editor;


//--- Checkbox ---
Editor::CheckboxCommand::CheckboxCommand(bool& check) : pChecked(check) {}

void Editor::CheckboxCommand::Undo()
{
	pChecked = !pChecked;
}

void Editor::CheckboxCommand::Redo()
{
	pChecked = !pChecked;
}


//--- Input Char ---
Editor::InputCommand::InputCommand(char* storedVar, char* inputVar, int length)
{
	len = length;

	storedLocation = storedVar;
	inputLocation = inputVar;

	strcpy_s(prevVal, storedVar);
	strcpy_s(curVal, inputVar);
}

void Editor::InputCommand::Undo() 
{
	strcpy_s(nextVal, curVal);
	strcpy_s(curVal, prevVal);

	prevVal[0] = 0;

	for (int i = 0; i < len; i++)
	{
		storedLocation[i] = curVal[i];
	}

	inputLocation = 0;
}

void Editor::InputCommand::Redo() 
{
	strcpy_s(prevVal, curVal);
	strcpy_s(curVal, nextVal);

	nextVal[0] = 0;

	for (int i = 0; i < len; i++)
	{
		storedLocation[i] = curVal[i];
	}

	inputLocation = 0;
}


//--- Slider ---
Editor::SliderCommand::SliderCommand(int* storedVar, int* inputVar, int min)
{
	storedLocation = storedVar;
	inputLocation = inputVar;

	prevVal = *storedVar;
	curVal = *inputVar;
	nextVal = min - 1;

	minVal = min;
};

void Editor::SliderCommand::Undo() 
{
	nextVal = curVal;
	curVal = prevVal;

	prevVal = minVal-1;

	*storedLocation = curVal;
	*inputLocation = curVal;
}

void Editor::SliderCommand::Redo() 
{
	prevVal = curVal;
	curVal = nextVal;

	nextVal = minVal - 1;

	*storedLocation = curVal;
	*inputLocation = curVal;
}


//--- Input Float ---
Editor::InputFloat::InputFloat(float* storedVar, float* inputVar)
{
	storedLocation = storedVar;
	inputLocation = inputVar;

	prevVal = *storedVar;
	curVal = *inputVar;
}

void Editor::InputFloat::Undo()
{
	nextVal = curVal;
	curVal = prevVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}

void Editor::InputFloat::Redo()
{
	prevVal = curVal;
	curVal = nextVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}

//--- Input String ---
Editor::InputString::InputString(string* storedVar, string* inputVar)
{
	storedLocation = storedVar;
	inputLocation = inputVar;

	prevVal = *storedVar;
	curVal = *inputVar;
}

void Editor::InputString::Undo()
{
	nextVal = curVal;
	curVal = prevVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}

void Editor::InputString::Redo()
{
	prevVal = curVal;
	curVal = nextVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}


//--- Input Int ---
Editor::InputInt::InputInt(int* storedVar, int* inputVar)
{
	storedLocation = storedVar;
	inputLocation = inputVar;

	prevVal = *storedVar;
	curVal = *inputVar;
}

void Editor::InputInt::Undo()
{
	nextVal = curVal;
	curVal = prevVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}

void Editor::InputInt::Redo()
{
	prevVal = curVal;
	curVal = nextVal;

	*storedLocation = curVal;
	*inputLocation = curVal;
}