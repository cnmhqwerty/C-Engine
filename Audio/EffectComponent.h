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
		int delay;
		bool isDelayed;

	public:
		EffectComponent(SoundManager* sound, const string& fileName, bool isDelayed) : Component(), sound(sound), fileName(fileName), loop(loop), delay(delay), isDelayed(isDelayed) { }

		EffectComponent(SoundManager* sound, const string& fileName, bool, int delay, bool isDelayed) :
			Component(), sound(sound), fileName(fileName), loop(loop), delay(delay), isDelayed(isDelayed)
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

		/*
		* This needs populating - currently returns to prevent error
		*/
		void Sleep(int delay) { return; }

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
				if (isDelayed)
				{
					Sleep(delay);
				}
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