#pragma once
//#include <SDL_mixer.h>
#include "Component.h"
#include "../Graphics/SpriteRendererComponent.h"
#include "../Audio/EffectComponent.h"
#include "../Audio/MusicComponent.h"
#include "../Physics/Physics.h"
namespace Runtime {
	class TransformComponent : public Component
	{
	public:
		float m_xPos;
		float m_yPos;
		float m_xScale;
		float m_yScale;
		float m_rotation;

		TransformComponent(uint32_t ownerID) : Component(ownerID), m_xPos(0.0f), m_yPos(0.0f), m_xScale(1.0f), m_yScale(1.0f), m_rotation(0.0f) {}
		TransformComponent(uint32_t ownerID, float x, float y, float xscale, float yscale, float rotate) : Component(ownerID), m_xPos(x), m_yPos(y), m_xScale(xscale), m_yScale(yscale), m_rotation(rotate) { }
		~TransformComponent() {}

		void Start() override {}
		void Update() override {}

		void AssignNewValues(float xpos, float ypos, float xscale, float yscale, float rotation) {
			m_xPos = xpos;
			m_yPos = ypos;
			m_xScale = xscale;
			m_yScale = yscale;
			m_rotation = rotation;
		}

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override { return new TransformComponent(ownerID, m_xPos, m_yPos, m_xScale, m_yScale, m_rotation); }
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

		// Function to duplicate component from an existing object
		Component* DuplicateComponent(uint32_t newID) override { return nullptr; }
	};
}