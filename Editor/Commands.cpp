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


//--- Input ---
//Need to change system - change to only storing memory location of stored input as a reference, store all other values locally, 
//otherwise just overrides each time so can't have multiple undos 
Editor::InputCommand::InputCommand(char* storedVar, char* inputVar)
{
	storedLocation = storedVar;
	inputLocation = inputVar;

	strcpy_s(prevVal, storedVar);
	strcpy_s(curVal, inputVar);

	storedLen = strlen(prevVal);
	curLen = strlen(inputVar);
}

void Editor::InputCommand::Undo() 
{
	strcpy_s(nextVal, curVal);
	strcpy_s(curVal, prevVal);

	prevVal[0] = 0;

	for (int i = 0; i < strlen(nextVal); i++) 
	{
		storedLocation[i] = curVal[i];
	}

	inputLocation = 0;
}

void Editor::InputCommand::Redo() 
{
	/*for (int i = 0;i < curLen;i++)
	{
		*(prevVal + i) = *(curVal + i);
		storedLen = curLen;
	}

	for (int i = 0;i < nextLen;i++)
	{
		*(curVal + i) = *(nextVal + i);
		curLen = nextLen;
	}
	nextLen = 0;*/
}