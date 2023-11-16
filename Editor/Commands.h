#pragma once

#include <iostream>
#include "Stack.h"
#include "imgui.h"

#include "EditVariables.h"

namespace Editor {

	class Commands
	{

	public:

		virtual ~Commands() {}

		virtual void Undo() {}
		virtual void Redo() {}
	};

	class CheckboxCommand : public Commands
	{
		bool& pChecked;

	public:
		CheckboxCommand(bool& check);

		virtual ~CheckboxCommand() {}
		virtual void Undo() override;
		virtual void Redo() override;

	};

	class InputCommand : public Commands 
	{
		/*std::string& prevVal;
		std::string& curVal;
		std::string& nextVal;*/

		const char* BLANKCHAR[20];

		char* storedLocation;
		char* inputLocation;

		char prevVal[20];
		char curVal[20];
		char nextVal[20];
		
		int storedLen;
		int curLen;
		int nextLen;

	public:
		InputCommand(char* storedVar, char* inputVar);

		virtual ~InputCommand() {}
		virtual void Undo() override;
		virtual void Redo() override;

	};

	class checkTestWindow
	{
		bool muted = false;
		Stack *undoStack;
		Stack *redoStack;

		//EditVariables inputBox = *new EditVariables("test",undoStack,redoStack);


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

				//inputBox.InputVar();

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
