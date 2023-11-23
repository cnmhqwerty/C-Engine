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
		bool loop;
	public:

		MusicComponent(SoundManager* sound, char const* fileName, bool loop) :
			Component(), sound(sound), fileName(fileName), loop(loop)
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
		}

	};
}
