#pragma once
#include "stdafx.h"
#include "TransformComponent.h"
#include "GameObject.h"
#include <vector>
#include <algorithm>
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

		void AddSpritesToList(vector<GameObject*>& spriteList, vector<GameObject*> objectList)
		{
#if 0 // HL - doesn't compile and I don't have time to find out why. Shouldn't be on main branch
			Graphics::SpriteRenderComponent* pSprite = nullptr;
			for (GameObject* object : objectList)
			{
				pSprite = object->GetComponent<Graphics::SpriteRenderComponent>();
				if (pSprite != nullptr)
				{
					//const SpriteRendererComponent& constPSprite = const_cast<const SpriteRendererComponent&>(*pSprite);
					spriteList.push_back(object);
				}
			}
#endif
		}
		vector<GameObject*> AddSpritesToList()
		{

			vector<GameObject*> spriteList;
#if 0 // HL - doesn't compile and I don't have time to find out why. Shouldn't be on main branch
			Graphics::SpriteRenderComponent* pSprite = nullptr;
			for (GameObject* object : m_objects)
			{
				pSprite = object->GetComponent<Graphics::SpriteRenderComponent>();
				if (pSprite != nullptr)
				{
					//const SpriteRendererComponent& constPSprite = const_cast<const SpriteRendererComponent&>(*pSprite);
					spriteList.push_back(object);
				}

				//do same for children
				
				// HL - this needs fixing - shouldn't be on the main branch if it doesn't compile
				//AddSpritesToList(spriteList, object->children);
			}
			std::sort(spriteList.begin(), spriteList.end());
#endif
			return spriteList;
		}

		void RenderHierarchy();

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

