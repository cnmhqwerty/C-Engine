#include "SoundManager.h"
#include "SDL_mixer.h"
#include "test.cpp"

SoundManager* SoundManager::s_Instance = nullptr;

SoundManager::SoundManager() 
{
	if (Mix_OpenAudio(FREQ, MIX_DEFAULT_FORMAT, 2, CHUNK_SIZE) < 0)
		std::cerr << Mix_GetError() << std::endl;
}
//music
void SoundManager::PlayMusic(std::string id) 
{
	if(Mix_PlayMusic(m_MusicMap[id], -1)== -1)
		std::cerr << Mix_GetError() << ":" << id << std::endl;
}

void SoundManager::LoadMusic(std::string id, std::string source) 
{
	Mix_Music* music = Mix_LoadMUS(source.c_str());
	if (music != nullptr)
		m_MusicMap[id] = music;
	else
		std::cerr << "Failed to load music from file: " << source << " - " << Mix_GetError() << std::endl;
}

//sfx
void SoundManager::PlayEffect(std::string id)
{
	if (Mix_PlayChannel(-1, m_EffectMap[id], 0) == -1)
		std::cerr << Mix_GetError() << ":" << id << std::endl;
}

void SoundManager::LoadEffect(std::string id, std::string source)
{
	Mix_Chunk* effect = Mix_LoadWAV(source.c_str());
	if (effect != nullptr)
		m_EffectMap[id] = effect;
	else
		std::cerr << "Failed to load sound effect from file: " << source << " - " << Mix_GetError() << std::endl;
}


void SoundManager::Clean()
{
	for (MusicMap::iterator i = m_MusicMap.begin(); i != m_MusicMap.end(); i++)
		Mix_FreeMusic(i->second);
	for (EffectMap::iterator i = m_EffectMap.begin(); i != m_EffectMap.end(); i++)
		Mix_FreeChunk(i->second);

	m_MusicMap.clear();
	m_EffectMap.clear();
	std::cout << "audio system has been cleaned" << std::endl;
}
