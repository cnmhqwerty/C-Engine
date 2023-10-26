#include "Stack.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace Editor;

void Stack::Add(stack_object obj)
{
	std::vector<stack_object> stackTemp;
	stackTemp.push_back(obj);

	for (int i = 0;i < stack.size();i++) 
	{
		stackTemp.push_back(stack.at(i));
	}

	stack = stackTemp;
}

void Stack::RemoveTop()
{
	stack_object front = stack.front();

	std::vector<stack_object> stackTemp;

	for (int i = 1;i < stack.size();i++)
	{
		stackTemp.push_back(stack.at(i));
	}

	//stack.at(stack.size()) -> 0

	stack = stackTemp;
}

stack_object* Stack::ReturnTop()
{
	return &(stack.front());
}
std::vector<stack_object> Stack::ReturnStack()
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