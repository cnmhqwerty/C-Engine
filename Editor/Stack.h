#pragma once
#include "Editor.h"
#include <string>
#include <iostream>
#include <vector>
#include <string>

//#include "Commands.h"

namespace Editor
{
    class Commands;

	class Stack
	{
        int stackSize = 0;
        std::vector<Commands*> stack;

	public:

        Stack() 
        {
            //stack = std::vector<Commands>();
        };

        void Add(Commands *obj);
        void RemoveTop();
        Commands* ReturnTop();
        std::vector<Commands*> ReturnStack();
        int ReturnSize();
		bool IsEmpty();
        Commands* ReturnAndRemove();
        void Empty();
	};
}