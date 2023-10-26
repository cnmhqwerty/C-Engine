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
		void Start();
		void Update();
		
		/*template<class T>*/
		void AddComponent(Component* c)
		{
			c->SetOwner(this);
			components.push_back(c);
			//dynamic_cast<Component*>(new T(this))
		}

		template<class T>
		Component* GetComponent(/*const T& comp*/)
		{
			for (auto componentAuto : components)
			{
				Component* component = componentAuto;
				if (dynamic_cast<T*>(component) != nullptr)
				{
					return component;
				}
			}

			return nullptr;
		}
	};
}