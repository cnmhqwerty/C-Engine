#pragma once
#include "Editor.h"
#include <string>
#include <vector>

namespace Editor
{

    class asset_folders
    {
    public:
        std::string name;
        std::vector<asset_folders> subFolders;  // Add this line for sub-folders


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
        std::wstring destinationFolder;
        virtual ~assetwindow();

        // Function to display sub-folders recursively
        void DisplaySubFolders(asset_folders& folder);
        static std::wstring getFilePath(const std::wstring& folderName);
    };


}








