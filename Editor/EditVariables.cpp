#include "EditVariables.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

using namespace Editor;

/*void EditVariables::SetupVariableInput()
{
    //input = "";
    //storedInput = "0";
    input = 5;
    storedInput = '0';
}*/

//change so initialiser takes type and sets as that type. atoi() converts from string to int, atof
void EditVariables::InputVar()
{
    ImGui::Text(widgetName.c_str());

    ImGui::InputTextWithHint(widgetLabel.c_str(), storedInput, input, 8);

    if (input[0] != 0&&ImGui::IsWindowFocused()&&ImGui::IsKeyPressed(ImGuiKey_Enter))
    {
        redoStack->Empty();
        undoStack->Add(new InputCommand(storedInput, input));
        strcpy_s(storedInput, input);
        input[0] = 0;
    }
}

int EditVariables::ReturnInt() 
{
    try
    {
        return atoi(storedInput);
        throw (storedInput);
    }
    catch(char storedInput)
    {
        std::cout << "can't return, not a number" << std::endl;
    }
}

std::string EditVariables::ReturnString()
{
    try
    {
        return storedInput;
        throw (storedInput);
    }
    catch (char storedInput)
    {
        std::cout << "can't return, not a string" << std::endl;
    }
}

float EditVariables::ReturnFloat()
{
    try
    {
        return atof(storedInput);
        throw (storedInput);
    }
    catch (char storedInput)
    {
        std::cout << "can't return, not a float" << std::endl;
    }
}