#include "AssetWindow.h"
#include "EditorUtil.h"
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

//function declarations

assetwindow::assetwindow(EditorUtil& values)
{
    unsigned int fSize = folders.size();//number of folders
    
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
                    std::wstring fileExtension = values.getFileExtension(selectedFilePath);
                    std::wstring importDestinationFolder = values.destinationFolder;

                    //supported file type check
                    bool isSupported = false;
                    
                    //check the type and redirect to correct folder
                    if ((fileExtension == L"png") || (fileExtension == L"PNG")) {
                        importDestinationFolder += L"Images\\";
                        isSupported = true;
                    }
                    else if ((fileExtension == L"wav") || (fileExtension == L"WAV")) {
                        importDestinationFolder += L"Audio\\";
                        isSupported = true;
                    }
                    else if ((fileExtension == L"lua") || (fileExtension == L"LUA")) {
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
            std::wstring displayDestinationFolder = values.destinationFolder;
            displayDestinationFolder += folderIndex;
            std::wstring fileList = values.ListFilesInFolder(displayDestinationFolder);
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

