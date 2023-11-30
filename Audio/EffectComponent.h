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
			
		}

		void PlaySfx() 
		{
			if (loop) 
			{
				while (loop) {
					SoundManager::Instance()->PlayEffect("Sound1", 0);
				}
			}
			else if (!loop) 
			{
				SoundManager::Instance()->PlayEffect("Sound1", 0);
			}
			
		}

		void Volume(Mix_Music* music, int volume)
		{
			SoundManager::Instance()->SetVolume(music, volume);
		}

		void Panning(int left, int right) {
			SoundManager::Instance()->SetPanning(left, right);
		}

		void ReverseStereo(int distance) 
		{
			SoundManager::Instance()->SetDistance(distance);
		}

		void Position(int angle, int distance) 
		{
			SoundManager::Instance()->SetPosition(angle,distance);
		}

		void Clean()
		{
			SoundManager::Instance()->Clean();
		}

		void Pause() 
		{

			SoundManager::Instance()->TogglePlay();
		}
		virtual Component* DuplicateComponent(uint32_t newID) { return nullptr; }
	};
};