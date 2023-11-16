#pragma once

namespace Runtime
{
	class TransformComponent : Component
	{
	public:
		float xPos;
		float yPos;

		TransformComponent(float x, float y) : Component(), xPos(x), yPos(y) {}
		~TransformComponent() {}

		void Start() {}
		void Update() {}
	};
}
