#pragma once
#include "stdafx.h"
#include "GameObject.h"
#include <vector>
#include <string>
#include <set>
//#include "../Graphics/SpriteRendererComponent.h"

namespace Runtime
{
	class HierachyManager
	{
		std::vector < GameObject* > m_objects;
		// List of object IDs
		std::vector<uint32_t> m_hierarchyIDs;
		uint32_t m_currentID;
		uint32_t IncrementID();
		const uint32_t CreateNewID();
		const void MakeIDUnique(uint32_t& id);

	public:
		HierachyManager() : m_currentID(0) {}

		const std::vector < GameObject* >& GetObjects()
		{
			return m_objects;
		}

		void RenderHierarchy(vector<GameObject*> objects)
		{
			Graphics::SpriteRenderComponent* pSprite = nullptr;
			for (GameObject* object : objects)
			{
				//go through all the children and call recursively call to get to all the objects
				if (object->GetChildren().size() > 0)
				{
					RenderHierarchy(object->GetChildren());
				}
#if 1
				//Find the render component and call draw sprite
				if ((pSprite = object->GetComponent<Graphics::SpriteRenderComponent>()) != nullptr)
				{
					// set the sprite position based on transform component
					TransformComponent* t = object->GetComponent<Runtime::TransformComponent>();
					if (t != nullptr)
					{
						pSprite->SetPosOnScreen(t->m_xPos, t->m_yPos, t->m_xScale, t->m_yScale);
						pSprite->SetAngle(t->m_rotation);
					}
					pSprite->DrawSprite();
				}
#endif
			}
		}

		const bool DoesIDExist(uint32_t& newInt);
		void SetCurrentID(uint32_t newID);
		uint32_t GetCurrentID() { return m_currentID; }
		GameObject* FindObjectByID(std::vector<GameObject*> objects, const uint32_t objectID);

		GameObject* CreateObject();
		GameObject* CreateObject(string name, uint32_t id, string tag, uint32_t parentID);

		GameObject* DuplicateObject(GameObject* object);
	private:
		void DuplicateChild(GameObject* childObj, GameObject* objectParent);
		void DuplicateComponents(GameObject* newObject, GameObject* originalObject);
	public:
		GameObject* AddObject();
		GameObject* AddObject(string name);
		GameObject* AddObject(string name, uint32_t id, string tag);
		GameObject* AddObject(string name, uint32_t id, string tag, uint32_t parentID);
		GameObject* FindObject(string name);
		void RemoveObject(string name);
		void Start();
		void Update();

		std::set<string> usedNames;
	};
}

