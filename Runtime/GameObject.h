#pragma once
#include "stdafx.h"
#include <string>
#include <vector>
#include "Component.h"


namespace Runtime
{
	class GameObject
	{
	public:
		std::string name;
		std::string tag;

		GameObject(std::string Name);

	private:
		std::vector<Component*> components;

	public:
		void Update();
		template<class T> void AddComponent();
		template<class T>
		Component* GetComponent(/*const T& comp*/);
	};
}