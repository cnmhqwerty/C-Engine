#pragma once
namespace Editor
{
    class UiValues
    {
    public:
        UiValues();
        virtual ~UiValues();


        //bools for ui and spritye renderer
        bool spriteRenderer;
        bool uiRenderer;
        //dropdown for imgs
        // unsure on this just yet
        //int for a slider
        int transparency;
    };
}