#include "stdafx.h"
#include "HierachyManager.h"
#include "EngineRuntime.h"

Runtime::GameObject* Runtime::HierachyManager::FindObjectByID(std::vector<GameObject*> objects, const uint32_t objectID)
{
	// Search the current object vector to find a gameobject by ID
	auto it = objects.begin();
	while (it != objects.end())
	{
		// Check id
		if ((*it)->GetID() == objectID) { return (*it); }

		// Search through children
		if ((*it)->GetChildren().size() > 0) {
			GameObject* obj = FindObjectByID((*it)->GetChildren(), objectID);
			if (obj != nullptr) { return obj; }
		}

		it++;
	}
	return nullptr;
}

Runtime::GameObject* Runtime::HierachyManager::CreateObject()
{
	GameObject* obj = new GameObject(this, CreateNewID());
	obj->Enable();
	obj->SetVisible();
	return obj;
}

Runtime::GameObject* Runtime::HierachyManager::CreateObject(string name, uint32_t id, Runtime::TagProperty* tag, uint32_t parentID)
{
	MakeIDUnique(id);
	return new GameObject(this, name, id, tag, parentID);
}

Runtime::GameObject* Runtime::HierachyManager::DuplicateObject(GameObject* object)
{
	// Create a new object
	GameObject* dupeObject = new GameObject(this, "Object", CreateNewID(), object->m_tag, object->GetParentID());
	if (object->GetParentID() == 0) {
		m_objects.push_back(dupeObject);
	}
	else {
		object->GetParent()->SetChild(dupeObject);
	}

	// Components
	DuplicateComponents(dupeObject, object);

	// Children
	DuplicateChild(dupeObject, object);

	// duplicate flags
	dupeObject->CopyFlags(*object);

	return dupeObject;
}

void Runtime::HierachyManager::DuplicateComponents(GameObject* newObject, GameObject* originalObject)
{
	// Loop through components in object passed in and create a new instance of each component to add to the new object
	for (int i = 0; i < originalObject->GetComponents().size(); i++) {
		Component* newComponent = originalObject->GetComponents()[i]->DuplicateComponent(newObject->GetID());
		// Skip to next component if it cannot be duplicated
		if (newComponent == nullptr) { continue; }
		else {
			// Assign new component created
			newObject->AddComponent(newComponent);
			//newObject->AddComponent(originalObject->GetComponents()[i]->DuplicateComponent(newObject->GetID()));
		}
	}
}

void Runtime::HierachyManager::DuplicateChild(GameObject* dupeObject, GameObject* objectParent)
{
	// Recurse through children
	for (GameObject* child : objectParent->GetChildren()) {
		// Create a new instance of the child
		GameObject* dupeChildObject = new GameObject(this, "Object", CreateNewID(), child->m_tag, child->GetParentID());
		dupeObject->SetChild(dupeChildObject);

		// Pass children
		DuplicateChild(dupeChildObject, child);

		// Loop components of child
		DuplicateComponents(dupeChildObject, child);
	}
}


Runtime::GameObject* Runtime::HierachyManager::AddObject()
{
	GameObject* newObject = new GameObject(this, CreateNewID());
	// default objects to visible and enabled
	newObject->SetVisible();
	newObject->Enable();
	// Add object to vector
	m_objects.push_back(newObject);

	return newObject;
}

Runtime::GameObject* Runtime::HierachyManager::AddObject(string name)
{
	GameObject* newObject = new GameObject(this, name, CreateNewID());

	// Add object to vector
	m_objects.push_back(newObject);

	return newObject;
}

Runtime::GameObject* Runtime::HierachyManager::AddObject(string name, uint32_t id, Runtime::TagProperty* tag)
{
	// Check ID is valid/unique
	MakeIDUnique(id);
	// Create new object
	GameObject* newObject = new GameObject(this, name, id, tag);

	// Add object to vector
	m_objects.push_back(newObject);

	return newObject;
}

Runtime::GameObject* Runtime::HierachyManager::AddObject(string name, uint32_t id, Runtime::TagProperty* tag, uint32_t parentID)
{
	// Check ID is valid/unique
	MakeIDUnique(id);

	// Create new object
	GameObject* newObject = new GameObject(this, name, id, tag, parentID);

	// Add object to vector
	m_objects.push_back(newObject);

	return newObject;
}

void Runtime::HierachyManager::Start()
{
	for (auto object : m_objects)
	{
		object->Start();
	}
}
void Runtime::HierachyManager::Update()
{
	auto it = m_objects.begin();
	for (int i = 0; i < m_objects.size(); )
	{
		if ((*(it + i))->needsDestroying())
		{
			RemoveObject((*(it + i))->name);
			continue;
		}
		if ((*(it+i))->isEnabled())
			(*(it + i))->Update();
		i++;
	}
}
void Runtime::HierachyManager::UpdateTransforms() //called by the Scene Viewer only
{
	auto it = m_objects.begin();
	while (it != m_objects.end())
	{
		(*it)->UpdateTransforms();
		++it;
	}
}

Runtime::GameObject* Runtime::HierachyManager::FindObject(string name)
{
	auto it = m_objects.begin();
	while (it != m_objects.end())
	{
		if ((*it)->name == name)
		{
			return *it;
		}
		GameObject* inChildren = (*it)->Find(name);
		if (inChildren != nullptr)
			return inChildren;
		++it;
	}
	return nullptr;
}

void Runtime::HierachyManager::RemoveObject(string name)
{
	auto it = m_objects.begin();
	while (it != m_objects.end())
	{
		if ((*it)->name == name)
		{
			delete* it;
			it = m_objects.erase(it);

			return;
		}
		if ((*it)->RemoveChild(name))
			return;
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

void Runtime::HierachyManager::AddSpritesToList(vector<Runtime::GameObject*>& spriteList, vector<Runtime::GameObject*> objectList)
{
	Graphics::SpriteRenderComponent* pSprite = nullptr;
	UI::TextComponent* pText = nullptr;
	for (Runtime::GameObject* object : objectList)
	{
		if (object->isEnabled() && object->isVisible())
		{
			pText = object->GetComponent<UI::TextComponent>();
			pSprite = object->GetComponent<Graphics::SpriteRenderComponent>();
			if (pSprite != nullptr)
			{
				//const SpriteRendererComponent& constPSprite = const_cast<const SpriteRendererComponent&>(*pSprite);
				spriteList.push_back(object);
			}
			else if (pText != nullptr) {
				spriteList.push_back(object);
			}
		}
	}
}
vector<Runtime::GameObject*> Runtime::HierachyManager::AddSpritesToList()
{
	vector<Runtime::GameObject*> spriteList;
	Graphics::SpriteRenderComponent* pSprite = nullptr;
	UI::TextComponent* pText = nullptr;
	for (Runtime::GameObject* object : m_objects)
	{
		if (object->isEnabled() && object->isVisible())
		{
			pText = object->GetComponent<UI::TextComponent>();
			pSprite = object->GetComponent<Graphics::SpriteRenderComponent>();
			if (pSprite != nullptr)
			{
				//const SpriteRendererComponent& constPSprite = const_cast<const SpriteRendererComponent&>(*pSprite);
				spriteList.push_back(object);
			}
			else if (pText != nullptr) {
				spriteList.push_back(object);
			}

			//do same for children
			AddSpritesToList(spriteList, object->children);
		}
	}
	// HL commented this out for now until sprites have a z element added
	//std::sort(spriteList.begin(), spriteList.end());
	vector<Runtime::GameObject*> test = spriteList;
	return test;
	//return spriteList;
}


void Runtime::HierachyManager::RenderHierarchy()
{
	vector<GameObject*> spritesList = AddSpritesToList();
	for (GameObject* object : spritesList)
	{
		// Get text pos
		// set the sprite position based on transform component
		TransformComponent* t = object->GetComponent<Runtime::TransformComponent>();
		Graphics::SpriteRenderComponent* pSprite = object->GetComponent<Graphics::SpriteRenderComponent>();
		UI::TextComponent* pText = object->GetComponent<UI::TextComponent>();
		if (t != nullptr)
		{
			if (pSprite != nullptr) {
				pSprite->SetPosOnScreen(t->m_xAbs, t->m_yAbs, t->m_xScaleAbs, t->m_yScaleAbs);
				pSprite->SetAngle(t->m_rotAbs);
			}
			if (pText != nullptr) {
				pText->SetPosOnScreen(t->m_xAbs, t->m_yAbs, t->m_xScaleAbs, t->m_yScaleAbs);
				pText->SetAngle(t->m_rotAbs);
			}
		}
		if (pSprite != nullptr) { pSprite->DrawSprite(); }
		if (pText != nullptr) {	pText->RenderText(); }
	}
}

#pragma region ID Functions
void Runtime::HierachyManager::SetCurrentID(uint32_t newID)
{
	m_currentID = newID;
}

uint32_t Runtime::HierachyManager::IncrementID()
{
	// Check current ID has reached limit and ensure it doesn't equal 0
	m_currentID++;
	if (m_currentID == 0) { m_currentID = 1; }
	return m_currentID;
}

const uint32_t Runtime::HierachyManager::CreateNewID()
{
	// Create a new Unique ID for an Object (Check it doesn't already exist)
	uint32_t newID = IncrementID();

	// Ensure the newID is unique to the hierarchy
	while (DoesIDExist(newID)) {
		newID = IncrementID();
	}
	m_hierarchyIDs.push_back(newID);
	return newID;
}

const bool Runtime::HierachyManager::DoesIDExist(uint32_t& newInt)
{
	// Check whether vector of id's contains the passed in integer
	return std::find(m_hierarchyIDs.begin(), m_hierarchyIDs.end(), newInt) != m_hierarchyIDs.end() ? true : false;
}

const void Runtime::HierachyManager::MakeIDUnique(uint32_t& id)
{
	// Check ID is in list
	while (DoesIDExist(id)) {
		id = IncrementID();
	}
	// Add ID to list
	m_hierarchyIDs.push_back(id);
}
#pragma endregion