#pragma once
#include <string>


namespace Runtime
{
	class GameObject
	{
	public:
		std::string name;
		std::string tag;

		GameObject(std::string Name);
	};
}