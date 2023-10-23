#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"

Runtime::GameObject::GameObject(std::string Name)
{
	name = Name;
}

void Runtime::GameObject::Update()
{
	for (auto componentAuto : components)
	{
		Component* component = *componentAuto;
		component.Update();
	}
}

template<class T>
void Runtime::GameObject::AddComponent()
{
	components.push_back((new T())*);
}

template<class T>
Runtime::Component* Runtime::GameObject::GetComponent(/*const T& comp*/)
{
	for (auto componentAuto : components)
	{
		Component* component = *componentAuto;
		if (dynamic_cast<T>(component) != nullptr)
		{
			return component;
		}
	}
	
	return nullptr;
}