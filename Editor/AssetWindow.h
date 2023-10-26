#pragma once
#include "Editor.h"
#include <string>

namespace Editor
{
    class assetwindow
    {
    public:
        assetwindow();
        virtual ~assetwindow();
    };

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


}











/*
#include "Editor.h"

#pragma once
#ifndef ASSET_WINDOW_H
#define ASSET_WINDOW_H

#include <vector>
#include <string>

namespace Editor {

    class AssetWindow {
    public:
        //AssetWindow(std::vector<std::string>& assets);
        void Render();

        AssetWindow();//{}

    private:
        std::vector<std::string>& assets;
    };

#endif // ASSET_WINDOW_H
}*/