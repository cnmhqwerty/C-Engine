#pragma once
#include <iostream>
#include <windows.h>
#include <Commdlg.h> 
#include <codecvt>
#include <vector>

namespace Editor
{
    class EditorUtil
    {
    public:
        EditorUtil();
        virtual ~EditorUtil();

        //sound
        const static int MAX_SIZE=10;
        bool isMuted;
        bool isLooped;
        bool playOnAwake;
        bool unstarted;
        char buttonDisplay[MAX_SIZE];
        int  priority;
        int  pitch;
        int  reverb;
        int  volume;
        double soundPlayFromSeconds;
        std::wstring selectedAudioFile;
        static std::wstring destinationFolder;
        static wchar_t projectPath[MAX_PATH];

        //effect
        int  effectVolume;
        bool effectIsLooped;
        bool effectIsMuted;
        int  effectPanningLeft;
        int  effectPanningRight;
        float effectPositionAngle;
        float effectPositionDistance;
        std::wstring selectedEffectFile;



        static std::wstring getFilePath(const std::wstring& folderName);
        static std::wstring getFileExtension(const std::wstring& filePath);
        static std::wstring ListFilesInFolder(const std::wstring& folderPath);
        static std::string  wstringTochar(const wchar_t* passable);
        static std::vector<std::wstring> ListFilesInFolderAsVector(const std::wstring& folderPath);
        static void SetSelectedItem(EditorUtil& values, const std::wstring& selectedItem);


        void ShowAudioContextMenu();

    };
}