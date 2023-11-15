#pragma once
//#include <SDL_mixer.h>
#include "Component.h"

namespace Runtime {
	class SoundEffectComponent : Component {
		bool loop;
		std::string m_path;
		//Mix_Chunk* m_clip;
	public:
		SoundEffectComponent() : loop(false), Component() {}
		virtual ~SoundEffectComponent();

		void Start() override;
		void Update() override;
	};


	class MusicComponent : Component {
	public:
		MusicComponent() : Component() {}
		virtual ~MusicComponent();

		void Start() override;
		void Update() override;
	};
}