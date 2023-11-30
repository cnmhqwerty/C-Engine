#pragma once
#include <SDL.h>
#include <iostream>
#include <vector>
#include <string>
using namespace std;


//help with the creating the graphics and taking input for the editor using sdl - https://www.youtube.com/watch?v=o0nyxxWRPnA&t=36s

namespace Tester
{

    SDL_Color pink = { 255,192,203 };

    const char* title = "TEST EDITOR";
    //const char* c = str.c_title;
    int width = 500, height = 500;
    SDL_Renderer* renderer;
    SDL_Window* window;
    SDL_Texture* screen;
    SDL_Rect screensize;
    int frameCount, timerFPS, lastFrame, fps, lastTime;
    int setFPS = 60;
    SDL_Point mouse;
    const Uint8* keystates;
    Uint32 mousestate;
    SDL_Event event;
    bool running;

    void init() {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
        SDL_Init(SDL_INIT_EVERYTHING);
        window =
            SDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                width, height, SDL_WINDOW_SHOWN);
        renderer = SDL_CreateRenderer(
            window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        running = 1;
        screensize.x = screensize.y = 0;
        screensize.w = width;screensize.h = height;
        screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, width, height);
    }

    void init(const char* t, int w, int h) {
        title = t;
        width = w;
        height = h;
        init();
    }

    void input() {
        keystates = SDL_GetKeyboardState(NULL);
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }
        mousestate = SDL_GetMouseState(&mouse.x, &mouse.y);
    }

    void begin_render() {
        SDL_SetRenderTarget(renderer, screen);
        SDL_SetRenderDrawColor(renderer, pink.r, pink.g, pink.b, pink.a);
        SDL_RenderClear(renderer);
        frameCount++;
        timerFPS = SDL_GetTicks() - lastFrame;
        if (timerFPS < (1000 / setFPS)) {
            SDL_Delay((1000 / setFPS) - timerFPS);
        }
    }

    void end_render() {
        SDL_SetRenderTarget(renderer, NULL);
        SDL_RenderCopy(renderer, screen, &screensize, &screensize);
        SDL_RenderPresent(renderer);
    }

    void quit() {
        running = 0;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void loop() {
        lastFrame = SDL_GetTicks();
        if (lastFrame >= (lastTime + 1000)) {
            lastTime = lastFrame;
            fps = frameCount;
            frameCount = 0;
        }
        input();
    }

    void drawpoint(int x, int y) { SDL_RenderDrawPoint(renderer, x, y); }
    void drawpoint(int x, int y, int b) {
        int c = 255 * b;
        SDL_SetRenderDrawColor(renderer, c, c, c, 255);
        SDL_RenderDrawPoint(renderer, x, y);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    }



}
