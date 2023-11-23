#pragma once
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



	public:
		MusicComponent(SoundManager* sound, char const* fileName) :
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

		}

		void Pause()
		{
			SoundManager::Instance()->TogglePlay();
		}

		void Clean()
		{
			SoundManager::Instance()->Clean();
		}

		virtual Component* DuplicateComponent(uint32_t newID) override
		{
			// we don't allow duplication of sound components
			return nullptr;
		}



	};
}
