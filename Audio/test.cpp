#include "SoundManager.h"
#include "SDL.h"

int main(int argc, char* argv[])
{
	// Initialize SDL and SDL_mixer
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return 1;
	}

	if (Mix_OpenAudio(FREQ, MIX_DEFAULT_FORMAT, 2, CHUNK_SIZE) < 0) {
		std::cerr << "SDL_mixer initialization failed: " << Mix_GetError() << std::endl;
		return 1;
	}

	// Create an instance of the SoundManager
	//SoundManager soundManager();

	SoundManager::Instance()->LoadMusic("Sound1", "Path TO File Goes In Here");
	SoundManager::Instance()->LoadEffect("Sound2", "Path TO File Goes In Here");
	// Load audio files
	//soundManager.LoadMusic("Sound1", "Path TO File Goes In Here");
	//soundManager.LoadEffect("Sound2", "path to file goes in here ");

	// Play the loaded music and sound effect
	SoundManager::Instance()->PlayMusic("Sound1");
	SoundManager::Instance()->PlayEffect("Sound2", 0);
	//soundManager.PlayMusic("Sound1");
	//soundManager.PlayEffect("Sound2");

	// Wait for a while to hear the audio (you can add a delay here)

	// Clean up resources when testing is done
	//soundManager().Clean();

	// Clean up SDL and SDL_mixer
	Mix_CloseAudio();
	SDL_Quit();

	return 0;
}
