#pragma once
#include "imgui.h"
#include <iostream>
#include "Stack.h"

namespace Editor {

	class Commands
	{

	public:
		//Commands();
		virtual ~Commands() {}
		virtual void Execute();
		virtual void Undo();
	};

	class CheckboxCommand : public Commands
	{
		static bool* pChecked;

	public:
		CheckboxCommand(bool& check);
		CheckboxCommand(bool* v);
		virtual ~CheckboxCommand() {}
		void Execute() {};
		void Undo() {};
		void Redo() {};

		bool* wasBool;
		bool isBool;

	};

	class checkTestWindow
	{
		bool muted = false;
		Stack *undoStack;
		Stack *redoStack;


		public:

		checkTestWindow(Stack &undo,Stack &redo)
		{
			undoStack = &undo;
			redoStack = &redo;
		}

		void Window() 
		{
			if (ImGui::Begin("Audio"))
			{
				if (ImGui::Checkbox("Mute", &muted)) 
				{
					muted = !muted;
					undoStack->Add(*new CheckboxCommand(muted));
				}
			}ImGui::End();
		}
	};

	class stackTestWindow 
	{
		Stack* undoStack;
		Stack* redoStack;

		public:

		stackTestWindow(Stack& undo, Stack& redo) 
		{
			undoStack = &undo;
			redoStack = &redo;
		}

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
			}
		}
	};
}
