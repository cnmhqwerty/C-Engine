#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <string>

#include "EditCheckBoxes.h"
#include "Stack.h"

namespace Editor
{
    class StackTest
    {
        EditCheckboxes widget;

    public:

        StackTest(EditCheckboxes& testCheck)
        {
            widget = testCheck;
        };

        void Run() 
        {
            if (ImGui::Begin("TestWindow")) 
            {
                widget.CheckBox();
            }
            ImGui::End();
        }

    };
}