#pragma once
#include "Component.h"

namespace Runtime
{
	class TransformComponent : Component
	{
	public:
		float xPos;
		float yPos;

		TransformComponent() : Component(), xPos(0.0f), yPos(0.0f) {}
		TransformComponent(float x, float y) : Component(), xPos(x), yPos(y) {}
		~TransformComponent() {}

		void Start() {}
		void Update() {}

	};
}
