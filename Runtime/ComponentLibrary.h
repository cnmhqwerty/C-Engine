#pragma once
//#include <SDL_mixer.h>
#include "Component.h"

namespace Runtime {

	class SoundEffectComponent : public Component {
		bool loop;
		std::string m_path;
		//Mix_Chunk* m_clip;
	public:
		SoundEffectComponent() : loop(false), Component() {}
		virtual ~SoundEffectComponent();

		void Start() override;
		void Update() override;
	};

	class CameraComponent : public Component {
	public:
		CameraComponent() : Component() {}
		virtual ~CameraComponent();

		void Start() override;
		void Update() override;
		void ViewPort();
		void ViewFinder();
		void SetBounds();
	};

	class MusicComponent : public Component {
	public:
		MusicComponent() : Component() {}
		virtual ~MusicComponent();

		void Start() override;
		void Update() override;
	};

	class ColliderComponent : public Component {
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

	class AudioSourceComponent : public Component {
		AudioSourceComponent() : Component() {}
		virtual ~AudioSourceComponent();

		void Start() override;
		void Update() override;
	};

	class AudioListenerComponent : public Component {
		AudioListenerComponent() : Component() {}
		virtual ~AudioListenerComponent();

		void Start() override;
		void Update() override;
	};

	class GravityComponent : public Component {
		GravityComponent() : Component() {}
		virtual ~GravityComponent();

		void Start() override;
		void Update() override;
	};
	
}