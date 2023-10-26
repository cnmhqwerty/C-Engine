#pragma once
#include "Editor.h"
#include "Commands.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

namespace Editor
{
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