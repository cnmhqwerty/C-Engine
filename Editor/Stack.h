#pragma once
#include "Editor.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

//#include "Commands.h"

class Editor::Commands;


namespace Editor
{

    class stack_object
    {
        Editor::Commands command;
    public:

        //template <typename T> stack_object(T  object)
        stack_object(Commands obj)
        {
            //obj = object;
            command = obj;
        }
    };

	class Stack
	{
        int stackSize = 0;
        std::vector<Commands> stack;

	public:

        void Add(Commands obj);
        void RemoveTop();
        Commands* ReturnTop();
        std::vector<Commands> ReturnStack();
        int ReturnSize();
		bool IsEmpty();
        Commands* ReturnAndRemove();
	};
}