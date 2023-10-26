#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"

using namespace Runtime;
std::set<string> Runtime::GameObject::usedNames;

Runtime::GameObject::GameObject()
{
	name = "";
}
Runtime::GameObject::GameObject(string name)
{
	name = name;
}

void Runtime::GameObject::ChangeName(string name)
{
	if (this->name != "")
	{
		set<string>::iterator previousName = usedNames.find(this->name);
		usedNames.erase(previousName);
	}
	if (usedNames.count(name) > 0)
	{
		int number = seperateNumberFromString(name);
		number++;
		name = name + std::to_string(number);
	}
	usedNames.insert(name);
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

