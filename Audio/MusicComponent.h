#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"

namespace Audio
{
	class MusicComponent : public Runtime::Component
	{
	public:

		SoundManager* sound;
		string fileName;
		bool playonawake;
		Mix_Music* music;
		int delay, volume = 100;
		bool isDelayed;

		bool GetIsDelayed() { return isDelayed; }
		void SetIsDelayed(bool m_isDelayed) { isDelayed = m_isDelayed; }

		int GetDelayed() { return delay; }
		void SetDelayed(int m_delay) { delay = m_delay; }

		bool GetPlayOnAwake() { return playonawake; }
		void SetPlayOnAwake(bool m_playonawake) { playonawake = m_playonawake; }

		string GetFileName() { return fileName; }
		void SetFileName(string m_fileName) { fileName = m_fileName; }

		SoundManager* GetSound() { return sound; }
		void SetSound(SoundManager* m_sound) { sound = m_sound; }

		Mix_Music* GetMusic() { return music; }
		void SetGetMusic(Mix_Music* m_music) { music = m_music; }

		MusicComponent(SoundManager* sound, char const* fileName, bool playonawake, Mix_Music* music, int delay, bool isDelayed) :
			Component(), sound(sound), fileName(fileName), playonawake(playonawake),music(), delay(delay), isDelayed(isDelayed)
		{

		}

		MusicComponent(SoundManager* sound) : Component()
		{
			fileName = "";
			playonawake = false;
			delay = 0;
			isDelayed = false;
		}

		virtual void Start() override
		{
			SoundManager::Instance()->InitMixer();
			SoundManager::Instance()->LoadMusic("Sound1", fileName);
			if (playonawake) 
			{
				if (isDelayed) 
				{
					Sleep(delay);
				}
				Play();
			}
		}


		virtual void Update() override
		{

		}

		void Play() 
		{
			SoundManager::Instance()->PlayMusic("Sound1");
		}

		void Volume(Mix_Music* music)
		{
			SoundManager::Instance()->SetVolume(music, volume);
		}

		void Toggle()
		{
			SoundManager::Instance()->TogglePlay();
			//toggles between pause and resume
		}

		void GetPos(Mix_Music* music) {
			SoundManager::Instance()->GetMusicPosition(music);
		}

		void SetPos(double pos) 
		{
			SoundManager::Instance()->SetMusicPosition(pos);
		}

		void Clean()
		{
			SoundManager::Instance()->Clean();
		}

		virtual Component* DuplicateComponent(uint32_t newID) { return nullptr; }
	};
}
