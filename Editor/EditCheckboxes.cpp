#include "EditCheckboxes.h"

using namespace Editor;

void EditCheckboxes::CheckBox() 
{
	if (ImGui::Checkbox(label.c_str(), &value))
	{
		redoStack->Empty();
		undoStack->Add(new CheckboxCommand(value));
	}
}

bool EditCheckboxes::ReturnBool() { return value; }

