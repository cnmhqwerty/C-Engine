#include "Stack.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace Editor;

void Stack::Add(Commands obj)
{
	std::vector<Commands> stackTemp;
	stackTemp.push_back(obj);

	for (int i = 0;i < stack.size();i++) 
	{
		stackTemp.push_back(stack.at(i));
	}

	stack = stackTemp;
}

void Stack::RemoveTop()
{
	Commands front = stack.front();

	std::vector<Commands> stackTemp;

	for (int i = 1;i < stack.size();i++)
	{
		stackTemp.push_back(stack.at(i));
	}

	//stack.at(stack.size()) -> 0

	stack = stackTemp;
}

Commands* Stack::ReturnTop()
{
	return &(stack.front());
}

Commands* Stack::ReturnAndRemove() 
{
	Commands* toReturn = ReturnTop();
	RemoveTop();
	return toReturn;
}

std::vector<Commands> Stack::ReturnStack()
{
	return stack;
}

int Stack::ReturnSize()
{
	return stack.size();
}

bool Stack::IsEmpty() 
{
	return stack.size() == 0;
}