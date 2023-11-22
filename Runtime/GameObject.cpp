#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"
#include <iostream>
#include "HierachyManager.h"
using namespace Runtime;
//std::set<string> Runtime::GameObject::usedNames;

Runtime::GameObject::GameObject(HierachyManager* owner, string name, uint32_t id, string tag) : owner(owner), m_id(id), tag(tag)
{
	ChangeName(name);
	Init();
}

Runtime::GameObject::GameObject(HierachyManager* owner, string name, uint32_t id, string tag, uint32_t parentID) : owner(owner), m_id(id), tag(tag)
{
	ChangeName(name);
	Init();
	// Search the hierarchy for the parent (by ID)
	if (parentID != 0) { parent = owner->FindObjectByID(parentID); }
}

Runtime::GameObject::GameObject(HierachyManager* owner)
{
	this->owner = owner;
	ChangeName("Object");
	Init();
}

Runtime::GameObject::GameObject(string name, HierachyManager* owner)
{
	this->owner = owner;
	ChangeName(name);
	Init();
}
Runtime::GameObject::~GameObject()
{
	set<string>::iterator previousName = owner->usedNames.find(this->name);
	owner->usedNames.erase(previousName);
}

void Runtime::GameObject::Init()
{
	parent = nullptr;
	// Create Transform component (Add to component list)
	components.push_back((Component*)new TransformComponent(0.0f, 0.0f));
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