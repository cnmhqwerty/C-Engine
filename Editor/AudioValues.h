#pragma once

namespace Editor
{
    class AudioValues
    {

    public:
        AudioValues();
        virtual ~AudioValues();

        bool isMuted;
        bool isLooped;
        bool playOnAwake;
        bool unstarted;
        char buttonDisplay;
        int  priority;
        int  pitch;
        int  reverb;
        int volume;




    };
}