#include "Commands.h"

using namespace Editor;

void CheckboxCommand::Execute() {
	isBool = !*wasBool;
	//Do the thing
}

void CheckboxCommand::Undo() {
	*wasBool = isBool;
	//undo the thing
}