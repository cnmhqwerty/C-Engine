#include "Commands.h"
#include "Stack.h"
using namespace Editor;

//--- Commands General ---
void Commands::Execute() {}

void Commands::Undo() {}

void Commands::Redo() {}


//--- Checkbox ---
Editor::CheckboxCommand::CheckboxCommand(bool& check) {
	pChecked = &check;
	////Exists soleley to test the undo button
	//if (ImGui::Begin("Command Test"))
	//{
	//	if (ImGui::Button("Add")){
	//		cmd->Execute();
	//	}
	//	if (ImGui::Button("Undo")) {
	//		cmd->Undo();
	//	}
	//}ImGui::End();
}

void Editor::CheckboxCommand::Undo()
{
	*pChecked = !*pChecked;
}

void Editor::CheckboxCommand::Redo()
{
	*pChecked = !*pChecked;
}


//--- Input ---
Editor::InputCommand::InputCommand(char &prev, char &cur) 
{
	prevVal = &prev;
	curVal = &cur;
}

void Editor::InputCommand::Undo() 
{
	*nextVal = *curVal;
	*curVal = *prevVal;
	prevVal = 0;
}

void Editor::InputCommand::Redo() 
{
	*prevVal = *curVal;
	*curVal = *nextVal;
	nextVal = 0;
}