#include "stdafx.h"
#include "HierachyManager.h"

Runtime::GameObject* Runtime::HierachyManager::AddObject()
{
	GameObject* newObject = new GameObject(this);

	objects.push_back(newObject);

	return newObject;
}

Runtime::GameObject* Runtime::HierachyManager::AddObject(string name)
{
	GameObject* newObject = new GameObject(name,this);

	objects.push_back(newObject);

	return newObject;
}

Runtime::GameObject* Runtime::HierachyManager::AddObject(string name, uint32_t id, string tag)
{
	GameObject* newObject = new GameObject(this, name, id, tag);

	objects.push_back(newObject);

	return newObject;
}

void Runtime::HierachyManager::Start()
{
	for (auto object : objects)
	{
		object->Start();
	}
}
void Runtime::HierachyManager::Update()
{
	for (auto object : objects)
	{
		object->Update();
	}
}

Runtime::GameObject* Runtime::HierachyManager::FindObject(string name)
{
	auto it = objects.begin();
	while (it != objects.end())
	{
		if ((*it)->name == name)
		{
			return *it;
		}
		++it;
	}
}

void Runtime::HierachyManager::RemoveObject(string name)
{
	auto it = objects.begin();
	while (it != objects.end())
	{
		if ((*it)->name == name)
		{
			delete* it;
			it = objects.erase(it);

			break;
		}
		++it;
	}

	/*
		for (auto object : objects)
		{
			if (object->name == name)
			{

				delete object;
				break;
			}

		}
		*/
}
