#include "AssetWindow.h"
#include "Editor.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <vector>
#include <windows.h>
#include <Commdlg.h> 
#include <codecvt>


using namespace Editor;

//folders declaration & init
std::vector<asset_folders> folders = { asset_folders("Images"), asset_folders("Audio"), asset_folders("Scripts") };

//variable declaration
char newFolderNameBuffer[256] = "";//emmpty string char array
OPENFILENAME ofn;//OPENFILENAME object
wchar_t szFile[100] ;//array of wide characters
wchar_t projectPath[MAX_PATH];//array of wide characters of size Max_Path

//function declarations
std::wstring getFileExtension(const std::wstring& filePath);
std::wstring ListFilesInFolder(const std::wstring& folderPath);

assetwindow::assetwindow()
{
    unsigned int fSize = folders.size();//number of folders
    GetModuleFileName(NULL, projectPath, MAX_PATH); //full path of the current executable
    destinationFolder = getFilePath(L"\\Assets\\");
    
    if (ImGui::Begin("Asset Window"))
    {
        ImGui::Separator();

        if (ImGui::BeginPopupContextWindow()) // Right click options 
        {
            if (ImGui::MenuItem("Import..."))
            {
               //Configure the OPENFILENAME structure for displaying an Open File dialog
                ZeroMemory(&ofn, sizeof(ofn));//clear garbage data
                ofn.lStructSize = sizeof(ofn);//set size
                ofn.hwndOwner = NULL;//no window is the corner of the dialog
                ofn.lpstrFile = szFile;//buffer to save file path
                ofn.lpstrFile[0] = '\0';//set the init buffer to empty
                ofn.nMaxFile = sizeof(szFile);//max size file path buffer
                ofn.lpstrFilter = __TEXT("All\0");//filter set to all types of files
                ofn.nFilterIndex = 1;//1 for all types
                ofn.lpstrFileTitle = NULL;//file tytle not used
                ofn.nMaxFileTitle = 0;//max buffer for file title
                ofn.lpstrInitialDir = NULL;//current directory for dialog
                ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;//ensure the path and the file exist

                //Save File dialog
                if (GetSaveFileNameW(&ofn))
                {

                    std::wstring selectedFilePath(szFile);//get the file path of the selected file
                    std::wstring fileExtension = getFileExtension(selectedFilePath);
                    std::wstring importDestinationFolder = destinationFolder;

                    //supported file type check
                    bool isSupported = false;
                    
                    //check the type and redirect to correct folder
                    if (fileExtension == L"png") {
                        importDestinationFolder += L"Images\\";
                        isSupported = true;
                    }
                    else if (fileExtension == L"wav") {
                        importDestinationFolder += L"Audio\\";
                        isSupported = true;
                    }
                    else if (fileExtension == L"lua") {
                        importDestinationFolder += L"Scripts\\";
                        isSupported = true;
                    }

                    //copy selected to destinationFolder
                    if (isSupported)
                    {
                        std::wstring destinationPath = importDestinationFolder + selectedFilePath.substr(selectedFilePath.find_last_of(L"\\") + 1);

                        if (CopyFile(selectedFilePath.c_str(), destinationPath.c_str(), FALSE))
                        {
                            wprintf(L"File saved to: %s\n", destinationPath.c_str());
                        }
                        else
                        {
                            DWORD error = GetLastError();//last failed operation error code

                            LPVOID errorMessage;//error code receiving pointer

                            //format error based on code
                            FormatMessage(
                                FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
                                NULL,
                                error,
                                0,
                                (LPWSTR)&errorMessage,
                                0,
                                NULL);

                            wprintf(L"File copy failed with error %d: %s\n", error, static_cast<LPWSTR>(errorMessage));

                            // Release the allocated memory for the error message
                            LocalFree(errorMessage);
                        }
                    }
                    else
                    {
                        wprintf(L"Unsupported file type.\n");
                    }
                }
                else
                {
                    // cancel or error in GetSaveFileNameW
                    DWORD error = CommDlgExtendedError();
                    if (error != 0)
                    {
                        wprintf(L"GetSaveFileNameW Error %d\n", error);
                    }
                    else
                    {
                        wprintf(L"User canceled the Save As dialog.\n");
                    }
                }

                
            }

            ImGui::EndPopup();
        }
    }


    // Tree node to display folder information
    for (unsigned int i = 0; i < fSize; i++)
    {
        if (ImGui::TreeNode((folders[i].name + "##" + std::to_string(i)).c_str()))
        {
            std::wstring folderIndex = L"\\"+ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(folders[i].name);
            std::wstring displayDestinationFolder = destinationFolder;
            displayDestinationFolder += folderIndex;
            std::wstring fileList = ListFilesInFolder(displayDestinationFolder);
            ImGui::Text("%ls", fileList.c_str());
            // Right-click on a folder to show options
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("FolderContextMenu");

            // Context menu for folders
            if (ImGui::BeginPopup("FolderContextMenu"))
            {
                // Add sub-folder option
                if (ImGui::MenuItem("Add Sub-Folder"))
                {
                        
                        
                    std::string newSubFolderName = "New Sub-Folder"; // Replace with user input
                    folders[i].subFolders.push_back(asset_folders(newSubFolderName));
                }

                ImGui::EndPopup();
            }

            // Recursively display sub-folders
            DisplaySubFolders(folders[i]);

            ImGui::TreePop();
        }
    }


    static char searchBuffer[256] = "";
    ImGui::InputText("-", searchBuffer, sizeof(searchBuffer));

    // Interactable box
    if (ImGui::Button("Search"))
    {
        std::cout << "Button clicked! Searching for: " << searchBuffer << std::endl;
    }

    ImGui::End();
}

///////////////////////////////////////////////////////////////////////////////////////

/*
   @brief Gets the extension of a file.
   @param The file path of the file we are looking at.
   @return A wstring containing the extension.
*/
std::wstring getFileExtension(const std::wstring& filePath) 
{
    //find the start of the extension
    size_t dotPosition = filePath.find_last_of(L'.');

    //if a dot is found in the string we are looking at we return the string coming after the dot
    if (dotPosition != std::wstring::npos) {
        return filePath.substr(dotPosition + 1);
    }

    return L"";
}

///////////////////////////////////////////////////////////////////////////////////////

/*
   @brief Finds the file path of a given folder.
   @param The name of the folder searching for.
   @return A wstring containing the folder path/destination.
*/
std::wstring assetwindow::getFilePath(const std::wstring& folderName)
{
    //remove the runtime bit of the path
    std::wstring searchString = L"\\x64\\Editor Debug\\Main.exe";

    size_t position = std::wstring(projectPath).find(searchString);

    if (position != std::wstring::npos)
    {
        projectPath[position] = L'\0';
    }

    //alterate the destination folder so it doesnt contain the runtime bit
    std::wstring destinationFolder = projectPath;

    //adding the folder given at the end of the path
    if (destinationFolder.back() != L'\\')
    {
        destinationFolder += folderName;
    }

    return destinationFolder;
}

///////////////////////////////////////////////////////////////////////////////////////

/* 
   @brief Lists all files in the specified folder.
   @param folderPath The path of the folder to list files from.
   @return A wstring containing the names of all files in the folder, separated by newline characters.
*/
std::wstring ListFilesInFolder(const std::wstring& folderPath) {

    WIN32_FIND_DATA foundFileData;
    HANDLE hFind = FindFirstFile((folderPath + L"\\*").c_str(), &foundFileData);

    std::wstring files;

    //checking for errors while opening the folder
    if (hFind != INVALID_HANDLE_VALUE) {
        while (true) {
            //check if in a file not a directory
            if (!(foundFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                files += foundFileData.cFileName;
                files += L"\n";
            }

            if (!FindNextFile(hFind, &foundFileData)) {
                // no more files
                break;
            }
        }

        FindClose(hFind);
    }
    else {
        files = L"Error while opening folder: " + folderPath;
        std::wcout << files << std::endl;
    }

    return files;
}

///////////////////////////////////////////////////////////////////////////////////////

void assetwindow::DisplaySubFolders(asset_folders& folder)
{
    for (unsigned int i = 0; i < folder.subFolders.size(); i++)
    {
        if (ImGui::TreeNode((folder.subFolders[i].name + "##" + std::to_string(i)).c_str()))
        {
            ImGui::Text("Folder Name: %s", folder.subFolders[i].name.c_str());


            // Right-click on a sub-folder to show options
            if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(1))
                ImGui::OpenPopup("SubFolderContextMenu");

            
            if (ImGui::BeginPopup("SubFolderContextMenu"))
            {
                // Add sub-folder option
                if (ImGui::MenuItem("Add Sub-Folder"))
                {
                    
                    
                    std::string newSubFolderName = "New Sub-Folder"; // Replace with user input
                    folder.subFolders[i].subFolders.push_back(asset_folders(newSubFolderName));
                }

                ImGui::EndPopup();
            }

            
            DisplaySubFolders(folder.subFolders[i]);

            ImGui::TreePop();
        }
    }
}

///////////////////////////////////////////////////////////////////////////////////////

assetwindow::~assetwindow()
{

}





// 1 - Being able to right click on the asset window and have different options (DONE)
// 2 - Being able to name the folders when clicking on "Add Folder". 
// 3 - Get rid of the add folder buttons and right click add folder.

// Have pre-made folders when running the code (E.G. Image folders, audio folders...)
// PNG, WAV, LUA (IMAGES, AUDIOS, SCRIPTS)...
// 3 - Being able to drag and move files & folders around in the asset window.

