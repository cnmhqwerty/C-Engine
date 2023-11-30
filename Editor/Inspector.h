#pragma once
#include "Editor.h"
#include <string>
#include <vector>
#include <EditorUtil.h>

namespace Editor
{
    class Inspector
    {
    public:
        void RunInspector(EditorUtil& values);
        //virtual ~Inspector();
        //static void UpdateSelection();
    };
}