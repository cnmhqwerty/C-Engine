#pragma once
#include "Editor.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

namespace Editor
{
    class Commands;
    /*class stack_object
    {
        void* obj;

    public:

        std::string name;
        Commands object;

        
        //template <typename T> stack_object(T  object);
        template <typename T> stack_object(std::string nam, T object)
        {
            obj = object;
            name = nam;
        }
    };*/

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