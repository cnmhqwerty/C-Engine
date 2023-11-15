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
Editor::InputCommand::InputCommand(char* storedVar, char* cur, int size, int prevLength, int curLength)
{
	prevVal = storedVar;

	curVal = cur;
	nextVal = new char[size];
	maxSize = size;
	prevLen = prevLength;
	curLen = curLength;
	nextLen = 0;
}

void Editor::InputCommand::Undo() 
{
	for (int i = 0;i < curLen;i++)
	{
		*(nextVal+i) = *(curVal+i);
		nextLen = curLen;
	}

	for (int i = 0;i < prevLen;i++)
	{
		*(curVal + i) = *(prevVal + i);
		curLen = prevLen;
	}

	prevVal = new char[maxSize];
	prevLen = 0;
}

void Editor::InputCommand::Redo() 
{
	for (int i = 0;i < curLen;i++)
	{
		*(prevVal + i) = *(curVal + i);
		prevLen = curLen;
	}

	for (int i = 0;i < nextLen;i++)
	{
		*(curVal + i) = *(nextVal + i);
		curLen = nextLen;
	}

	nextVal = new char[maxSize];
	nextLen = 0;
}