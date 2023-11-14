#pragma once

#include <iostream>
#include "Stack.h"
#include "imgui.h"

namespace Editor {

	class Commands
	{

	public:
		//Commands();
		virtual ~Commands() {}
		//virtual void Execute();
		virtual void Undo() {}
		virtual void Redo() {}
	};

	class CheckboxCommand : public Commands
	{
		bool& pChecked;

	public:
		CheckboxCommand(bool& check);
		CheckboxCommand(bool* v);
		virtual ~CheckboxCommand() {}
		//void Execute();
		virtual void Undo() override;
		virtual void Redo() override;

		bool* wasBool;
		bool isBool;

	};

	class InputCommand : public Commands 
	{
		std::string& prevVal;
		std::string& curVal;
		std::string& nextVal;

	public:
		InputCommand(std::string &prev, std::string &cur);
		virtual ~InputCommand() {}

		//void Execute();
		virtual void Undo() override;
		virtual void Redo() override;

	};

	class checkTestWindow
	{
		bool muted = false;
		Stack *undoStack;
		Stack *redoStack;


		public:

		checkTestWindow() : undoStack(nullptr), redoStack(nullptr){}

		checkTestWindow(Stack *undo,Stack *redo) : undoStack(undo), redoStack(redo){}

		void Window() 
		{
			if (ImGui::Begin("Audio2"))
			{
				if (ImGui::Checkbox("Mute", &muted)) 
				{
					std::cout << "1" << std::endl;
					undoStack->Add(new CheckboxCommand(muted));
				}
			}ImGui::End();
		}
	};

	class stackTestWindow 
	{
		Stack *undoStack;
		Stack *redoStack;

		public:

		stackTestWindow() : undoStack(nullptr), redoStack(nullptr) {}

		stackTestWindow(Stack *undo, Stack *redo) : undoStack(undo), redoStack(redo) {}

		void OpenWindow() 
		{
			if (ImGui::Begin("Stack")) 
			{
				if (ImGui::Button("Undo")) 
				{
					if (!(undoStack->IsEmpty())) 
					{
						undoStack->ReturnAndRemove()->Undo();
					}
				}
			}ImGui::End();

		}
	};
}
