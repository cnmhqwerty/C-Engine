#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"

namespace Audio
{
	class MusicComponent : public Runtime::Component
	{
		SoundManager* sound;
		char const* fileName;
		bool canLoop;
		
		
	public:

		MusicComponent(SoundManager* sound, char const* fileName, bool loop) :
			Component(), sound(sound), fileName(fileName), canLoop(loop)
		{

		}

		virtual void Start() override
		{
			SoundManager::Instance()->InitMixer();
			SoundManager::Instance()->LoadMusic("Sound1", fileName);
			SoundManager::Instance()->PlayMusic("Sound1");
			SoundManager::Instance()->SetVolume(40);
		}

		virtual void Update() override
		{
			
		}

		void Pause() 
		{
			SoundManager::Instance()->TogglePlay();
		}

		void Clean() 
		{
			SoundManager::Instance()->Clean();

		Component* DuplicateComponent(uint32_t newID) override
		{
			Component* newComp = new MusicComponent(sound, fileName, canLoop);
			return newComp;
		}
		
	};
};
