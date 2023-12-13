#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"
#include <Windows.h>

namespace Audio
{
	class EffectComponent : public Runtime::Component
	{

	public:
		SoundManager* sound;
		string fileName;
		bool loop;
		int delay;
		bool isDelayed;
		bool playonawake;

		bool GetIsDelayed() { return isDelayed; }
		void SetIsDelayed(bool m_isDelayed) { isDelayed = m_isDelayed; }

		int GetDelayed() { return delay; }
		void SetDelayed(int m_delay) { delay = m_delay; }

		bool GetLoop() { return loop; }
		void SetLoop(bool m_loop) { loop = m_loop; }

		string GetFileName() { return fileName; }
		void SetFileName(string m_fileName) { fileName = m_fileName; }

		SoundManager* GetSound() { return sound; }
		void SetSound(SoundManager* m_sound) { sound = m_sound; }

		EffectComponent(SoundManager* sound, const string& fileName, bool isDelayed) : Component(), sound(sound), fileName(fileName), loop(loop), delay(delay), isDelayed(isDelayed) { }

		EffectComponent(SoundManager* sound, const string& fileName, bool, int delay, bool isDelayed) :
			Component(), sound(sound), fileName(fileName), loop(loop), delay(delay), isDelayed(isDelayed)
		{
		}

		EffectComponent(SoundManager* sound) : Component(), sound(sound)
		{
			fileName = "";
			loop = false;
			playonawake = false;
			delay = 0;
			isDelayed = false;
		}

		virtual void Start() override
		{
			SoundManager::Instance()->InitMixer();
			SoundManager::Instance()->LoadEffect("Sound1", fileName);
			if ( playonawake )
				PlaySfx();
		}

		virtual void Update() override
		{
			
		}

		void PlaySfx() 
		{
			if (loop) 
			{
				// this is a busy loop which will lock the engine up. Probably not a great idea.
				while (loop) {
					SoundManager::Instance()->PlayEffect("Sound1", 0);
				}
			}
			else 
			{
				if (isDelayed) // this will also lock the engine up for the whole delay. This would only work on a separate thread.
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