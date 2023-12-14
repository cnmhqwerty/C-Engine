#pragma once

#include <iostream>
#include "Stack.h"
#include "imgui.h"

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
		char* storedLocation;
		char* inputLocation;

		char prevVal[999];
		char curVal[999];
		char nextVal[999];
		
		int len;

	public:
		InputCommand(char* storedVar, char* inputVar, int length);

		virtual ~InputCommand() {}
		virtual void Undo() override;
		virtual void Redo() override;

	};

	class InputFloat : public Commands 
	{
		float* storedLocation;
		float* inputLocation;

		float prevVal;
		float curVal;
		float nextVal;

	public:
		InputFloat(float* inputVar, float* storedVar);

		virtual ~InputFloat() {}
		virtual void Undo() override;
		virtual void Redo() override;
	};

	class InputString : public Commands
	{
		string* storedLocation;
		string* inputLocation;

		string prevVal;
		string curVal;
		string nextVal;

	public:
		InputString(string* inputVar, string* storedVar);

		virtual ~InputString() {}
		virtual void Undo() override;
		virtual void Redo() override;
	};

	/*class InputString()
	{
	};*/

	class SliderCommand : public Commands
	{
		int* storedLocation;
		int* inputLocation;

		int prevVal;
		int curVal;
		int nextVal;

		int minVal;

	public:
		SliderCommand(int *storedVar, int *inputVar, int min);

		virtual ~SliderCommand() {}
		virtual void Undo() override;
		virtual void Redo() override;

	};

	class InputInt : public Commands
	{
		int* storedLocation;
		int* inputLocation;

		int prevVal;
		int curVal;
		int nextVal;

	public:
		InputInt(int* inputVar, int* storedVar);

		virtual ~InputInt() {}
		virtual void Undo() override;
		virtual void Redo() override;
	};
}
