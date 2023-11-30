
#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <map>
#include <string>
#include <iostream>
#include <SDL_mixer.h>

#define FREQ 44100
#define CHUNK_SIZE 2048

using EffectMap = std::map < std::string, Mix_Chunk*>;
using MusicMap = std::map<std::string, Mix_Music*>;

class SoundManager
{
private:
	SoundManager();
	MusicMap m_MusicMap;
	EffectMap m_EffectMap;
	static SoundManager* s_Instance;
public:
	void Clean();

	void TogglePlay();
	int InitMixer();
	void SetVolume(Mix_Music* music, int v);
	//void Looping();
	//void PlayOnAwake(bool c);
	void SetPanning(int left, int right);
	void SetDistance(int distance);
	void SetPosition(int angle, int distance);
	void SetMusicPosition(double position);
	void GetMusicPosition(Mix_Music* music);
	void PlayMusic(std::string id);
	void LoadMusic(std::string id, std::string source);

	void PlayEffect(std::string id, int loops);
	void LoadEffect(std::string id, std::string source);

	inline static SoundManager* Instance() { return s_Instance = (s_Instance != nullptr) ? s_Instance : new SoundManager();}

};

#endif