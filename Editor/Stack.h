#pragma once
#include "Editor.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

namespace Editor
{
    class stack_object
    {
        //void* obj;

    public:

        std::string name;

        //template <typename T> stack_object(T  object)
        stack_object(std::string nam)
        {
            //obj = object;
            name = nam;
        }
    };

	class Stack
	{
        int stackSize = 0;
        std::vector<stack_object> stack;

	public:

        void Add(stack_object obj);
        void RemoveTop();
        stack_object* ReturnTop();
        std::vector<stack_object> ReturnStack();
        int ReturnSize();
		bool IsEmpty();

	};
}