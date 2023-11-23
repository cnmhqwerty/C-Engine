#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"

namespace Audio
{
	class EffectComponent : public Runtime::Component
	{
		SoundManager* sound;
		string fileName;
		bool loop;

	public:
		EffectComponent(SoundManager* sound, const string& fileName, bool loop) :
			Component(), sound(sound), fileName(fileName), loop(loop)
		{
		}

		virtual void Start() override
		{
			SoundManager::Instance()->InitMixer();
			SoundManager::Instance()->LoadEffect("Sound1", fileName);
		}

		virtual void Update() override
		{
			SoundManager::Instance()->PlayEffect("Sound1");
			SoundManager::Instance()->Clean();
			SoundManager::Instance()->TogglePlay();
		}
	};
};