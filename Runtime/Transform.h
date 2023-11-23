#pragma once

namespace Runtime
{
	class TransformComponent
	{
	public:
		float xPos;
		float yPos;

		TransformComponent(float x, float y) : xPos(x), yPos(y) {}
		~TransformComponent() {}
	};
}
