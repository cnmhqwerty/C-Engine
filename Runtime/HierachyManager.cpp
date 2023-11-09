#include "stdafx.h"
#include "HierachyManager.h"

void Runtime::HierachyManager::AddObject()
{
	GameObject *newObject = new GameObject();

	objects.push_back(newObject);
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
