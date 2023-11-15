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
Editor::InputCommand::InputCommand(std::string &prev, std::string &cur) : prevVal(prev), curVal(cur), nextVal(cur){}

void Editor::InputCommand::Undo() 
{
	nextVal = curVal;
	curVal = prevVal;
	prevVal = "";
}

void Editor::InputCommand::Redo() 
{
	prevVal = curVal;
	curVal = nextVal;
	nextVal = "";
}