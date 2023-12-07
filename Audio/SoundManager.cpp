#include "SoundManager.h"
#include "SDL_mixer.h"
#include "test.cpp"


SoundManager* SoundManager::s_Instance = nullptr;

SoundManager::SoundManager() 
{
	if (Mix_OpenAudio(FREQ, MIX_DEFAULT_FORMAT, 2, CHUNK_SIZE) < 0)
		std::cerr << Mix_GetError() << std::endl;
}

void SoundManager::SetVolume(Mix_Music* music, int v) 
{
	//Mix_Volume(MIX_CHANNEL_POST, v);
	//Mix_GetMusicVolume(music);
	//Mix_Volume(MIX_CHANNEL_POST , v);
	Mix_SetPanning(MIX_CHANNEL_POST, v, v);


}



/*int volume;
void SoundManager::SetVolume(int v) {
	volume = ((MIX_MAX_VOLUME * (v)) / 100);
	std::cout << volume;
	
}*/
//music


void SoundManager::LoadMusic(std::string id, std::string source) 
{
	Mix_Music* music = Mix_LoadMUS(source.c_str());
	if (music != nullptr)
		m_MusicMap[id] = music;
	else
		std::cerr << "Failed to load music from file: " << source << " - " << Mix_GetError() << std::endl;
}

void SoundManager::PlayMusic(std::string id) 
{
	if(Mix_PlayMusic(m_MusicMap[id], -1)== -1)
		std::cerr << Mix_GetError() << ":" << id << std::endl;
}
//sfx
void SoundManager::LoadEffect(std::string id, std::string source)
{
	Mix_Chunk* effect = Mix_LoadWAV(source.c_str());
	if (effect != nullptr)
		m_EffectMap[id] = effect;
	else
		std::cerr << "Failed to load sound effect from file: " << source << " - " << Mix_GetError() << std::endl;
}

void SoundManager::PlayEffect(std::string id, int loops)
{

	if (Mix_PlayChannel(MIX_CHANNEL_POST, m_EffectMap[id], loops) == -1)
		std::cerr << Mix_GetError() << ":" << id << std::endl;

}

void SoundManager::SetPanning(int left, int right)
{
	Mix_SetPanning(MIX_CHANNEL_POST, left, right);
}

void SoundManager::SetDistance(int distance) 
{
	Mix_SetDistance(MIX_CHANNEL_POST,  distance);
	/*Cause a channel to reverse its stereo.
		*
		* This is handy if the user has his speakers hooked up backwards, or you
		* would like to have a trippy sound effect.
		*
		*Calling this function with `flip` set to non - zero reverses the chunks's
		* usual channels.If `flip` is zero, the effect is unregistered.*/
}



void SoundManager::SetPosition(int angle, int distance)
{
	Mix_SetPosition(MIX_CHANNEL_POST, angle, distance);
	//*Set the "distance" of a channel.
	//*
	//*`distance` is an integer from 0 to 255 that specifies the location of the
	//* sound in relation to the listener.Distance 0 is overlapping the listener,
	//*and 255 is as far away as possible
	
}

void SoundManager::SetMusicPosition(double position)
{
	Mix_SetMusicPosition(position);
	
}


void SoundManager::GetMusicPosition(Mix_Music* music)
{
	Mix_GetMusicPosition(music);
}

/*
* File types
MUS_CMD,
MUS_WAV,
MUS_MOD,
MUS_MID,
MUS_OGG,
MUS_MP3,
MUS_MP3_MAD_UNUSED,
MUS_FLAC,
MUS_MODPLUG_UNUSED,
MUS_OPUS
*/

void SoundManager::TogglePlay() {
	if (Mix_PausedMusic() == 1) {
		Mix_ResumeMusic();
	}
	else {
		Mix_PauseMusic();
	}
}

int SoundManager::InitMixer() {
	Mix_Init(MIX_INIT_OGG);
	Mix_Init(MIX_INIT_MP3);
	Mix_Init(MIX_INIT_MOD);
	Mix_Init(MIX_INIT_OPUS);
	Mix_Init(MIX_INIT_FLAC);
	Mix_Init(MIX_INIT_MP3);

	SDL_Init(SDL_INIT_AUDIO);
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
		printf("SDL_Mixer couldnt init. Err: %s\n", Mix_GetError());
		return -1;
	}
	
	return 0;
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
