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
        int  priority;
        int  pitch;
        int  reverb;
        int volume;




    };
}