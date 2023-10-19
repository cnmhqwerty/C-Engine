#pragma once
#include "Editor.h"
#include <string>

namespace Editor
{
	class EditVariables
	{
		 //std::string input;
		 //std::string storedInput;

		 char input;
		 char storedInput;

		 char dispInput;
		 char dispStoredInput;

	public:

		void SetupVariableInput();
		void InputVar();

	};
}
