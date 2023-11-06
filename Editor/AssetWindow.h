#pragma once
#include "Editor.h"
#include <string>

namespace Editor
{
    class asset_folders
    {
    public:
        std::string name;
        asset_folders()
        {
            name = "Empty";
        }
        asset_folders(std::string Name)
        {
            name = Name;
        }
    };

    class assetwindow
    {
    public:
        assetwindow();
        virtual ~assetwindow();
    };
}









