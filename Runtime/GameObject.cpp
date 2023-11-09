#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"
#include <iostream>

using namespace Runtime;
std::set<string> Runtime::GameObject::usedNames;

Runtime::GameObject::GameObject()
{
	ChangeName("Object");
	parent = nullptr;
}

Runtime::GameObject::GameObject(string name)
{
	ChangeName(name);
	parent = nullptr;
}

void Runtime::GameObject::ChangeName(string name)
{
	cout << "original: " << name << endl;
	if (this->name != "")
	{
		set<string>::iterator previousName = usedNames.find(this->name);
		usedNames.erase(previousName);
	}
	if (usedNames.find(name) != usedNames.end())
	{
		int number = seperateNumberFromString(name);
		number++;
		cout << number << endl;
		name = name + std::to_string(number);
		ChangeName(name);
	}
	else
	{
		cout << "new: " << name << endl << endl;
		this->name = name;
		usedNames.insert(this->name);
	}
	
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

void Runtime::GameObject::SetParent(GameObject* parent)
{
	this->parent = parent;
	this->parent->children.push_back(this);
}

GameObject* Runtime::GameObject::GetParent()
{
	return parent;
}
