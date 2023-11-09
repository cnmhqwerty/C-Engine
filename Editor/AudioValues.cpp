#include "AudioValues.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


Editor::AudioValues::AudioValues()
{
    isMuted=false;
    isLooped=false;
    playOnAwake=false;
    unstarted = true;
    strcpy_s(buttonDisplay, "Play");
    pitch=0;
    reverb=0;
    volume=0;
    
}

Editor::AudioValues::~AudioValues()
{
}
