#pragma once

#include <iostream>
#include "Stack.h"
namespace Editor {

	class Commands
	{
	public:
		Commands();
		virtual ~Commands(){}
		virtual void Execute(Stack& stack);
		virtual void Undo(Stack& stack);
	};

	class CheckboxCommand : public Commands
	{
	public:
		void CheckboxCommands(Editor::Stack &undoStack, Editor::Stack &redoStack);
		CheckboxCommand() {}
		CheckboxCommand(bool* v) :
			wasBool{ v }
		{}
		virtual ~CheckboxCommand() {}
		void Execute(Stack& stack) {
			std::cout << "Done";
			//isBool = !*wasBool;    << this was intended to track state of checkbox but cannot figure out how to get the state to begin with
			//Do the thing
		};
		void Undo(Stack& stack) {
			//*wasBool = isBool;
			std::cout << "Undone";
		};

		bool* wasBool;
		bool isBool;

	};
}