#include "GameLoop.h";
#include <iostream>
#include <chrono>
#include <thread>


GameLoop::GameLoop()
{}
GameLoop::~GameLoop()
{}

void GameLoop::handleEvents()
{}

void GameLoop::update()
{}

void GameLoop::render()
{}

void GameLoop::clean()
{}

//stinky

bool isGameRunning = true;

int main() {
    // Starts game loop in  separate thread
    std::thread gameThread(GameLoop);

    // Waits for user input to exit game
    std::cout << "Press Enter to exit the game..." << std::endl;
    std::cin.get();

    // Set  to exit the game loop
    isGameRunning = false;

    // Join the game loop thread to ensure it has finished
    gameThread.join();

    return 0;
}

void GameLoop() {
    while (isGameRunning) {
        // Game logic goe here 

        std::cout << "Game is running..." << std::endl;

        // Sleep controls the framerate and 16 miliseconds is roughly 60 FPS)
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}