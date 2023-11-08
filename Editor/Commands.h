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
		virtual void Execute();
		virtual void Undo();
		void Redo();
	};

	class CheckboxCommand : public Commands
	{
		static bool* pChecked;

	public:
		CheckboxCommand(bool& check);
		CheckboxCommand(bool* v);
		virtual ~CheckboxCommand() {}
		void Execute();
		void Undo();
		void Redo();

		bool* wasBool;
		bool isBool;

	};

	class InputCommand : public Commands 
	{
		char* prevVal;
		char* curVal;
		char* nextVal;

	public:
		InputCommand(char &prev, char &cur);
		virtual ~InputCommand() {}

		void Execute();
		void Undo();
		void Redo();

	};

	class checkTestWindow
	{
		bool muted = false;
		Stack *undoStack;
		Stack *redoStack;


		public:

		checkTestWindow() {}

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

		stackTestWindow() {}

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
