#pragma once
#include <iostream>

namespace Editor
{
    class AudioValues
    {
    public:
        AudioValues();
        virtual ~AudioValues();

        const static int MAX_SIZE=10;
        bool isMuted;
        bool isLooped;
        bool playOnAwake;
        bool unstarted;
        char buttonDisplay[MAX_SIZE];
        int  priority;
        int  pitch;
        int  reverb;
        int volume;
        std::wstring selectedAudioFile;


    };
}