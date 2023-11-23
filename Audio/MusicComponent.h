#pragma once
#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"

class Audio
{
	class MusicComponent : public Runtime::Component
	{
		SoundManager* sound;
		char const* fileName;

		
		
	public:
		MusicComponent(SoundManager* sound, char const* fileName, bool loop) :
			Component(), sound(sound), fileName(fileName)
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
			SoundManager::Instance()->Clean();
			SoundManager::Instance()->TogglePlay();
		}

		
	};
};
