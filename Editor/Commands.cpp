#include "Commands.h"
#include <imgui.h>
using namespace Editor;

Commands *cmd = new CheckboxCommand();

void Editor::CheckboxCommand::CheckboxCommands() {
	//Exists soleley to test the undo button
	if (ImGui::Begin("Command Test"))
	{
		if (ImGui::Button("Add")){
			cmd->Execute();
		}
		if (ImGui::Button("Undo")) {
			cmd->Undo();
		}
	}ImGui::End();
}

Commands::Commands()
{
}

void Commands::Execute()
{
}

void Commands::Undo()
{
}
