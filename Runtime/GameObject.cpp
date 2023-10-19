#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"

Runtime::GameObject::GameObject(std::string Name)
{
	name = Name;
}

template<class T>
Runtime::Component* Runtime::GameObject::GetComponent(const T& comp)
{
	for (auto componentAuto : components)
	{
		Component* component = *componentAuto;
		if (dynamic_cast<T>(Component) != nullptr)
		{
			return component;
		}
	}

	return nullptr;
}