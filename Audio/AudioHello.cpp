#include "stdafx.h"
#include <iostream>
#include<AL/al.h>
#include "SoundManager.h"
#include "SDL.h"
#include <string>
#include "windows.h"
// placeholder file with a single function which says hello

namespace Audio
{
	void AudioHello()
	{
		
		std::cout << "hello from audio team member Molly" << std::endl;
		std::cout << "hello from audio team member Edd" << std::endl;
		std::cout << "hello from audio team member Rory" << std::endl;
		std::cout << "hello from audio team member 3" << std::endl;
		std::cout << "hello from audio team member 4" << std::endl;
		std::cout << "hello from audio team member 5" << std::endl;
		std::cout << "hello from audio team member 6" << std::endl;
	}

	int AudioPlay() 
	{

		// Initialize SDL and SDL_mixer
		if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
			std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
			return 1;
		}

		if (Mix_OpenAudio(FREQ, MIX_DEFAULT_FORMAT, 2, CHUNK_SIZE) < 0) {
			std::cerr << "SDL_mixer initialization failed: " << Mix_GetError() << std::endl;
			return 1;
		}

		// Create an instance of the SoundManager
		//SoundManager soundManager();

		//Sound effect plays once 
		//Music loops

		//SoundManager::Instance()->LoadMusic("Sound1", "..\\Assets\\RorysFaveMusic.wav");
		//SoundManager::Instance()->LoadMusic("Sound1", "..\\Assets\\RorysFavouriteSong.wav");
		SoundManager::Instance()->LoadEffect("Sound2", "..\\Assets\\explosion.wav");
		// Load audio files
		//soundManager.LoadMusic("Sound1", "Path TO File Goes In Here");
		//soundManager.LoadEffect("Sound2", "path to file goes in here ");

		// Play the loaded music and sound effect
		//SoundManager::Instance()->PlayMusic("Sound1");
		SoundManager::Instance()->PlayEffect("Sound2");
		//soundManager.PlayMusic("Sound1");
		//soundManager.PlayEffect("Sound2");

		// Wait for a while to hear the audio (you can add a delay here)

		// Clean up resources when testing is done
		
		//soundManager().Clean();

		// Clean up SDL and SDL_mixer
		
//		SDL_Quit();
		while (1)
			Sleep(10);
		//Mix_CloseAudio();
		return 0;
	}
}