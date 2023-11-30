#include "stdafx.h"
#include <iostream>
#include<AL/al.h>
#include "SoundManager.h"
#include "SDL.h"
#include <string>
#include "windows.h"
#include "TestEditor.h"
#include "MusicComponent.h"
#include "EffectComponent.h"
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
		
		int x;
		std::cout << "Do you want audio to loop? 1 for yes, 0 for no" << std::endl;

		std::cin >> x;

		// Create an instance of the SoundManager
		//SoundManager soundManager();

		//Sound effect plays once 
		//Music loops
		if (x == 1) 
		{
			SoundManager::Instance()->LoadMusic("Sound1", "..\\Assets\\explosion.wav");
			SoundManager::Instance()->PlayMusic("Sound1");
		}
		else if (x == 0) 
		{
			SoundManager::Instance()->LoadEffect("Sound2", "..\\Assets\\explosion.wav");
			SoundManager::Instance()->PlayEffect("Sound2", 0);
		}

		//SoundManager::Instance()->LoadMusic("Sound1", "..\\Assets\\RorysFaveMusic.wav");
		//SoundManager::Instance()->LoadMusic("Sound1", "..\\Assets\\WaterfallLoop.ogg");
		//SoundManager::Instance()->LoadEffect("Sound2", "..\\Assets\\explosion.wav");
		// Load audio files
		//soundManager.LoadMusic("Sound1", "Path TO File Goes In Here");
		//soundManager.LoadEffect("Sound2", "path to file goes in here ");

		// Play the loaded music and sound effect
		//SoundManager::Instance()->PlayMusic("Sound1");
		//SoundManager::Instance()->PlayEffect("Sound2");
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

	int AudioMain() 
	{
		char const* music = "..\\Assets\\Audio\\TTE_March.wav";
		char const* sound = "..\\Assets\\Audio\\GunHit.wav";
		bool playOnAwake = true;
		int delay= 4;
		bool isDelayed = true;
		Mix_Music* Music;
		Music = Mix_LoadMUS(music);

		MusicComponent comp(SoundManager::Instance(), music, playOnAwake, Music, delay, isDelayed);
		EffectComponent Ecomp(SoundManager::Instance(), sound, false);

		testEditor::init();
		/*SoundManager::Instance()->InitMixer();
		SoundManager::Instance()->LoadMusic("Sound1", music);
		SoundManager::Instance()->LoadEffect("Sound2", sound);
		SoundManager::Instance()->PlayMusic("Sound1");
		int volume = 0;*/
		comp.Start();
		Ecomp.Start();
		while (testEditor::running) {
			testEditor::loop();
			testEditor::begin_render();
			testEditor::end_render();
			comp.Volume(Music, 60);
			if (testEditor::keystates[SDL_SCANCODE_Q]) Ecomp.PlaySfx();
			//if (testEditor::keystates[SDL_SCANCODE_P]) Ecomp.P
			/*if (testEditor::keystates[SDL_SCANCODE_V]) */
			//{
			//	comp.Start();
			//	//comp.Update();
			//	/*volume = volume + 5;
			//	SoundManager::Instance()->SetVolume(volume);*/
			//}
		
		}
		
		testEditor::quit();

		return 0;
	}
}