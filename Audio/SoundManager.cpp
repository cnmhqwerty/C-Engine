#include "SoundManager.h"
#include "SDL_mixer.h"

SoundManager* SoundManager::s_Instance = nullptr;

SoundManager::SoundManager() 
{
	
	
	/*if (Mix_OpenAudio(FREQ, MIX_DEFAULT_FORMAT, 2, CHUNK_SIZE) < 0)
		std::cerr << Mix_GetError() << std::endl;
		*/
	//openaudio function in sdlmixer header file not working
}