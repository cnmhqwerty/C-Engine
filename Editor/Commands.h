#pragma once

#include <imgui_widgets.cpp>

namespace Editor {
	class Command
	{
	public:
		virtual ~Command() {}
		virtual void Execute() = 0;
		virtual void Undo() = 0;
	};

	class CheckboxCommand : public Command {

		bool* wasBool;
		bool isBool;

	public:
		virtual ~CheckboxCommand() {}
		CheckboxCommand(bool* v) :
			wasBool(v)
		{}
		void Execute();
		void Undo();
	};
}