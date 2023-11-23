#pragma once
#include "Component.h"

namespace Runtime
{
	class TransformComponent : public Component
	{
	public:
		float xPos;
		float yPos;

		TransformComponent() : Component(), xPos(0.0f), yPos(0.0f) {}
		TransformComponent(float x, float y) : Component(), xPos(x), yPos(y) { }
		TransformComponent(float x, float y, uint32_t ownerID) : Component(ownerID), xPos(x), yPos(y) { }
		~TransformComponent() {}

		void Start() {}
		void Update() {}

	};
}
