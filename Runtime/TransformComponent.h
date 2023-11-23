#pragma once
#include "Component.h"

namespace Runtime
{
	class TransformComponent : public Component
	{
	public:
		float xPos;
		float yPos;

		float xScale;
		float yScale;

		float rotation;

		TransformComponent() : Component(), xPos(0.0f), yPos(0.0f), xScale(1.0f), yScale(1.0f), rotation(0.0f) {}
		TransformComponent(float x, float y, float xscale, float yscale,float m_rotate) : Component(), xPos(x), yPos(y), xScale(xscale), yScale(yscale),rotation(m_rotate){ }
		TransformComponent(float x, float y, uint32_t ownerID, float xscale, float yscale, float m_rotate) : Component(ownerID), xPos(x), yPos(y) , xScale(xscale), yScale(yscale), rotation(m_rotate) { }
		~TransformComponent() {}




		void Start() {}
		void Update() {}

	};
}