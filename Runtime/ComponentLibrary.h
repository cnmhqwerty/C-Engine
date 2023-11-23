#pragma once
//#include <SDL_mixer.h>
#include "Component.h"

#include "../Graphics/SpriteRendererComponent.h"
#include "../Audio/EffectComponent.h"
#include "../Audio/MusicComponent.h"

namespace Runtime {
	class TransformComponent : public Component
	{
	public:
		float xPos;
		float yPos;
		float xScale;
		float yScale;
		float rotation;

		TransformComponent(uint32_t ownerID) : Component(ownerID), xPos(0.0f), yPos(0.0f), xScale(1.0f), yScale(1.0f), rotation(0.0f) {}
		TransformComponent(uint32_t ownerID, float x, float y, float xscale, float yscale, float m_rotate) : Component(ownerID), xPos(x), yPos(y), xScale(xscale), yScale(yscale), rotation(m_rotate) { }
		~TransformComponent() {}

		void Start() override {}
		void Update() override {}

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};
	
	class SoundEffectComponent : public Component {
		bool loop;
		std::string m_path;
		//Mix_Chunk* m_clip;
	public:
		SoundEffectComponent() : loop(false), Component() {}
		virtual ~SoundEffectComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
		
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

	class ColliderComponent : public Component {
		ColliderComponent() : Component() {}
		virtual ~ColliderComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};

	class SpriteRendererComponent : Component {
	public:
		SpriteRendererComponent() : Component() {}
		virtual ~SpriteRendererComponent();
		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};

	class AudioSourceComponent : public Component {
		AudioSourceComponent() : Component() {}
		virtual ~AudioSourceComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};

	class AudioListenerComponent : public Component {
		AudioListenerComponent() : Component() {}
		virtual ~AudioListenerComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};

	class GravityComponent : public Component {
		GravityComponent() : Component() {}
		virtual ~GravityComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};
	
}