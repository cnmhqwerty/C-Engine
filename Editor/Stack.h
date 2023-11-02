#pragma once
#include "Editor.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

#include "Commands.h"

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
        std::vector<Editor::Commands> stack;

	public:

        void Add(Editor::Commands obj);
        void RemoveTop();
        Editor::Commands* ReturnTop();
        std::vector<Editor::Commands> ReturnStack();
        int ReturnSize();
		bool IsEmpty();
        Editor::Commands* ReturnAndRemove();
	};
}