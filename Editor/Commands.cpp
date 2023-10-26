#include "Commands.h"
#include <imgui.h>
using namespace Editor;

Commands *cmd = new CheckboxCommand();

void Editor::CheckboxCommand::CheckboxCommands(Stack &stack) {
	//Exists soleley to test the undo button
	if (ImGui::Begin("Command Test"))
	{
		if (ImGui::Button("Add")){
			cmd->Execute(stack);
		}
		if (ImGui::Button("Undo")) {
			cmd->Undo(stack);
		}
	}ImGui::End();
}

Commands::Commands()
{
}

void Commands::Execute(Stack& stack){
	stack.Add(*new CheckboxCommand());
}

void Commands::Undo(Stack& stack)
{
	Commands* command = stack.ReturnAndRemove();
}
