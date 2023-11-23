#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"
#include <iostream>
#include "HierachyManager.h"
using namespace Runtime;
//std::set<string> Runtime::GameObject::usedNames;

Runtime::GameObject::GameObject(HierachyManager* owner)
{
	this->owner = owner;
	ChangeName("Object");
	parent = nullptr;
}

Runtime::GameObject::GameObject(string name, HierachyManager* owner)
{
	this->owner = owner;
	ChangeName(name);
	parent = nullptr;
}
Runtime::GameObject::~GameObject()
{
	set<string>::iterator previousName = owner->usedNames.find(this->name);
	owner->usedNames.erase(previousName);
}

void Runtime::GameObject::ChangeName(string name)
{
	//cout << "original: " << name << endl;
	if (this->name != "")
	{
		set<string>::iterator previousName = owner->usedNames.find(this->name);
		owner->usedNames.erase(previousName);
	}
	if (owner->usedNames.find(name) != owner->usedNames.end())
	{
		int number = seperateNumberFromString(name);
		number++;
		//cout << number << endl;
		name = name + std::to_string(number);
		ChangeName(name);
	}
	else
	{
		//cout << "new: " << name << endl << endl;
		this->name = name;
		owner->usedNames.insert(this->name);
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

std::vector<Component*> Runtime::GameObject::GetComponents()
{
	return components;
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

void Runtime::GameObject::SetChild(GameObject* child)
{
	this->children.push_back(child); //adds a new child
	this->children.back()->parent = this; //sets that child's parent to this object
}

std::vector<GameObject*> Runtime::GameObject::GetChildren()
{
	return children;
}

GameObject* Runtime::GameObject::Find(string name)
{
	for (auto child : children)
	{
		if (child->name == name)
			return child;
		GameObject* found = child->Find(name);
		if (found != nullptr)
			return found;
	}
	return nullptr;
}

bool Runtime::GameObject::RemoveChild(string name)
{
	auto it = children.begin();
	while (it != children.end())
	{
		if ((*it)->name == name)
		{
			delete* it;
			it = children.erase(it);
			return true;
		}
		if ((*it)->RemoveChild(name))
			return true;
		it++;
	}
	return false;
}