#include "stdafx.h"
#include "GameObject.h"
#include "Component.h"
#include <iostream>
#include "HierachyManager.h"
#include "EngineRuntime.h"
using namespace Runtime;
//std::set<string> Runtime::GameObject::usedNames;

Runtime::GameObject::GameObject(HierachyManager* owner, string name, uint32_t id, Runtime::TagProperty* tag) : owner(owner), m_id(id), m_tag(tag), Flaggable()
{
	ChangeName(name);
	Init(m_id);
}

Runtime::GameObject::GameObject(HierachyManager* owner, string name, uint32_t id, Runtime::TagProperty* tag, uint32_t parentID) : owner(owner), m_id(id), m_tag(tag), Flaggable()
{
	ChangeName(name);
	Init(m_id);
	// Search the hierarchy for the parent (by ID)
	if (parentID != 0) { parent = owner->FindObjectByID(owner->GetObjects(), parentID); }
}

Runtime::GameObject::GameObject(HierachyManager* owner, uint32_t id) : m_id(id), Flaggable()
{
	this->owner = owner;
	ChangeName("Object");
	Init(m_id);
}

Runtime::GameObject::GameObject(HierachyManager* owner, string name, uint32_t id) : m_id(id), Flaggable()
{
	this->owner = owner;
	ChangeName(name);
	Init(m_id);
}
Runtime::GameObject::~GameObject()
{
	set<string>::iterator previousName = owner->usedNames.find(this->name);
	owner->usedNames.erase(previousName);
}

void Runtime::GameObject::Init(uint32_t objectID)
{
	// Check tag
	if (m_tag == nullptr) { m_tag = *Runtime::EngineRuntime::GetTagManager()->GetTags()->begin(); }
	parent = nullptr;
	// Create Transform component (Add to component list)

	components.push_back(new TransformComponent(objectID, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f));
	// need to set owner for this component, since it isn't going through the AddComponent mechanism
	components.back()->SetOwner(this);
}

void Runtime::GameObject::SetTag(Runtime::TagProperty* newTag)
{
	m_tag = newTag;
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
//if box is checked 

//create bool if the component is checked in the inspector

void Runtime::GameObject::Update()
{
	//delete components
	auto componentIt = components.begin();
	for (int i = 0; i < components.size();)
	{
		if ((*(componentIt + i))->needsDestroying())//if marked for destruction, destroy and skip iteration (to account for the now missing component)
		{
			delete (*(componentIt + i));
			components.erase(componentIt + i);
		}
		i++;
	}
	//update components
	for (auto component : components)
	{
		component->Update();
	}
	// HL - update children here
	auto childrenIt = children.begin();
	for (int i = 0; i<children.size();)
	{
		if ((*(childrenIt + i))->needsDestroying())//if marked for destruction, destroy and skip update and iteration (to account for the now missing object)
		{
			owner->RemoveObject((*(childrenIt + i))->name);
			continue;
		}
		//update and iterate
		(*(childrenIt + i))->Update();
		i++;
	}
}

void Runtime::GameObject::UpdateTransforms()
{
	Runtime::TransformComponent* trans = GetComponent<Runtime::TransformComponent>();
	trans->Update();
	// HL - update children here
	for (auto c : children)
	{
		c->UpdateTransforms();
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

bool Runtime::GameObject::RemoveComponent(Component* comp) {

	auto it = components.begin();
	while (it != components.end())
	{
		if ((*it) == comp)
		{
			delete* it;
			it = components.erase(it);
			return true;
		}
		it++;
	}
	return false;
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
/*
bool Runtime::GameObject::ExcludeComponent(Component* comp) {

	auto it = components.begin();
	while (it != components.end()) {



	}
}
*/
