#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"

using namespace Runtime;

Runtime::GameObject::GameObject(std::string Name)
{
	name = Name;
}

void Runtime::GameObject::Start()
{
	for (auto component : components)
	{
		component->Start();
	}
}

void Runtime::GameObject::Update()
{
	for (auto component : components)
	{
		component->Update();
	}
}

