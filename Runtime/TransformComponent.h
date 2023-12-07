#pragma once
#include "Component.h"
#include <cmath>

namespace Runtime
{
	class TransformComponent : public Component
	{
	public:
		float m_xPos;
		float m_yPos;
		float m_zPos;
		float m_xScale;
		float m_yScale;
		float m_rotation;
		// absolute transform, calculated from parent at update time
		float m_xAbs, m_yAbs, m_rotAbs, m_xScaleAbs, m_yScaleAbs;

		TransformComponent(uint32_t ownerID) : Component(ownerID), m_xPos(0.0f), m_yPos(0.0f), m_xScale(1.0f), m_yScale(1.0f), m_rotation(0.0f),
		m_xAbs(0.0f), m_yAbs(0.0f), m_rotAbs(0.0f), m_xScaleAbs(1.0f), m_yScaleAbs(1.0f){}
		TransformComponent(uint32_t ownerID, float x, float y, float xscale, float yscale, float rotate) : Component(ownerID), m_xPos(x), m_yPos(y), m_xScale(xscale), m_yScale(yscale), m_rotation(rotate),
		m_xAbs(x), m_yAbs(y), m_rotAbs(rotate), m_xScaleAbs(xscale), m_yScaleAbs(yscale) { }
		~TransformComponent() {}

		void Start() override {}
		void Update() override;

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

}