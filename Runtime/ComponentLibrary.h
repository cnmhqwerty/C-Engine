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

	class ColliderComponent : Component {
		ColliderComponent() : Component() {}
		virtual ~ColliderComponent();

		void Start() override;
		void Update() override;
	};

	class SpriteRendererComponent : Component {
	public:
		SpriteRendererComponent() : Component() {}
		virtual ~SpriteRendererComponent();
		void Start() override;
		void Update() override;
	};

	class CameraComponent : Component {
	public:
		CameraComponent() : Component() {}
		virtual ~CameraComponent();
		void Start() override;
		void Update() override;
		void ViewPort();
		void ViewFinder();
		void SetBounds();

	};
}