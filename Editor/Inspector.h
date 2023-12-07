#pragma once
#include "Editor.h"
#include <string>
#include <vector>
#include <EditorUtil.h>
#include "EditCheckboxes.h"

namespace Editor
{
    class Inspector
    {
        EditCheckboxes checkbox;
    public:
        void RunInspector(EditorUtil& values);
        Inspector(){
            checkbox = EditCheckboxes();
        }
    };
}