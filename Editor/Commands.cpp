#include "Commands.h"
#include "Stack.h"
#include <imgui.h>
using namespace Editor;

//Commands *cmd = new CheckboxCommand();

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


//Editor::Commands::Commands()
//{
//}

void Commands::Execute(){
	//stack.Add(*new CheckboxCommand());
}

void Commands::Undo()
{
}
