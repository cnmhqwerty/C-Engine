#include "Stack.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "Commands.h"
using namespace Editor;

void Editor::Stack::Add(Commands *obj)
{
	std::vector<Commands*> stackTemp = std::vector<Commands*>();
	stackTemp.push_back(obj);

	for (int i = 0;i < stack.size();i++) 
	{
		stackTemp.push_back(stack.at(i));
	}

	stack = stackTemp;
}

void Editor::Stack::RemoveTop()
{
	Commands* front = stack.front();

	std::vector<Commands*> stackTemp = std::vector<Commands*>();

	for (int i = 1;i < stack.size();i++)
	{
		stackTemp.push_back(stack.at(i));
	}

	stack = stackTemp;
}

Commands* Editor::Stack::ReturnTop()
{
	return stack.front();
}

Commands* Editor::Stack::ReturnAndRemove()
{
	Commands* toReturn = ReturnTop();
	RemoveTop();
	return toReturn;
}

std::vector<Commands*> Editor::Stack::ReturnStack()
{
	return stack;
}

int Editor::Stack::ReturnSize()
{
	return stack.size();
}

bool Editor::Stack::IsEmpty()
{
	return stack.size() == 0;
}

void Editor::Stack::Empty() 
{
	while (!IsEmpty()) 
	{
		RemoveTop();
	}
}