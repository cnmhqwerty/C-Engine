#pragma once

#include <iostream>

namespace Editor {
	class Commands
	{
	public:
		Commands();
		virtual ~Commands(){}
		virtual void Execute();
		virtual void Undo();
	};

	class CheckboxCommand : public Commands
	{
	public:
		static void CheckboxCommands();
		CheckboxCommand() {}
		CheckboxCommand(bool* v) :
			wasBool{ v }
		{}
		virtual ~CheckboxCommand() {}
		void Execute() {
			std::cout << "Done";
			//isBool = !*wasBool;    << this was intended to track state of checkbox but cannot figure out how to get the state to begin with
			//Do the thing
		};
		void Undo() {
			//*wasBool = isBool;
			std::cout << "Undone";
		};

		bool* wasBool;
		bool isBool;

	};
}