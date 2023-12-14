#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <string>

#include "EditCheckBoxes.h"
#include "EditSliders.h"
#include "Stack.h"

namespace Editor
{
    class StackTest
    {
        EditCheckboxes widget;
        EditSliders  widget2;

    public:

        //StackTest(EditCheckboxes& testCheck, EditSliders& testSlider)
        //{
        //    widget = testCheck;
        //    widget2 = testSlider;
        //};

        StackTest(EditSliders& testSlider, Stack* undoStack, Stack* redoStack)
        {
            widget = EditCheckboxes("test", undoStack, redoStack);
            widget2 = testSlider;
        };

        void Run() 
        {
        }

    };
}