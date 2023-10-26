#include "Commands.h"
#include "Stack.h"
#include <imgui.h>
using namespace Editor;

Commands *cmd = new CheckboxCommand();

void Editor::CheckboxCommand::CheckboxCommands(Editor::Stack &undoStack, Editor::Stack& redoStack) {
	//Exists soleley to test the undo button
	if (ImGui::Begin("Command Test"))
	{
		if (ImGui::Button("Add")){
			cmd->Execute(undoStack);
		}
		if (ImGui::Button("Undo")) {
			cmd->Undo(undoStack);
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
