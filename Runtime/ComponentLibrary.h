#pragma once
//#include <SDL_mixer.h>
#include "Component.h"
#include "../Graphics/SpriteRendererComponent.h"
#include "../Audio/EffectComponent.h"
#include "../Audio/MusicComponent.h"
#include "../Physics/Physics.h"
#include "TransformComponent.h"
#include "..//UI/TextComponent.h"
//#include "..//UI/UIComponent.h"

namespace Runtime {
	class CameraComponent : public Component {
	public:
		CameraComponent() : Component() {}
		virtual ~CameraComponent();

		void Start() override;
		void Update() override;
		void ViewPort();
		void ViewFinder();
		void SetBounds();

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override { return nullptr; }
	};

	class ColliderComponent : public Component {
		ColliderComponent() : Component() {}
		virtual ~ColliderComponent();

		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override { return nullptr; }
	};

	class SpriteRendererComponent : Component {
	private:
		float renderPosition;///getter/setter tbc
	public:
		
		SpriteRendererComponent() : Component() {}
		virtual ~SpriteRendererComponent();
		void Start() override;
		void Update() override;

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}

		inline bool operator< (const SpriteRendererComponent& rhs) { return this->renderPosition < rhs.renderPosition; }
		inline bool operator> (const SpriteRendererComponent& rhs) { return &rhs < this; }
		inline bool operator<=(const SpriteRendererComponent& rhs) { return !(this > &rhs); }
		inline bool operator>=(const SpriteRendererComponent& rhs) { return !(this < &rhs); }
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

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override {}
	};

}