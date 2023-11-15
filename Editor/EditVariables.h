#pragma once
#include "Editor.h"
#include <cstring>
#include <string>
#include <cstdio>
#include <string.h>


namespace Editor
{
	class EditVariables
	{
		 const static int MAX_SIZE=20;

		 char input[MAX_SIZE];
		 char storedInput[MAX_SIZE];

		std::string labName;

	public:
		
		EditVariables(std::string name)
		{
			input[0] = 0;
			strcpy_s(storedInput, "0");
			labName = name;
		}
		
		void InputVar();
	};
}
