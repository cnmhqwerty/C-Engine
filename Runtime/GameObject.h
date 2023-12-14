#pragma once
#include "stdafx.h"
#include <iostream>
#include <string>
#include <vector>
#include "Component.h"
#include "ComponentLibrary.h"
#include "Flaggable.h"
#include "TagManager.h"
#include <set>

namespace Runtime
{
	class HierachyManager;
	class GameObject : public Flaggable
	{
	private:
		HierachyManager* owner;
		GameObject* parent;

		GameObject(HierachyManager* owner, string name, uint32_t id, Runtime::TagProperty* tag);
		GameObject(HierachyManager* owner, string name, uint32_t id, Runtime::TagProperty* tag, uint32_t parentID);
		GameObject(HierachyManager* owner, uint32_t id);
		GameObject(HierachyManager* owner, string name, uint32_t id);
	public:
		friend class HierachyManager;
		std::string name;
		Runtime::TagProperty* m_tag;

		std::vector<GameObject*> children;

		void SetTag(Runtime::TagProperty* newTag);

		void ChangeName(string name);
		~GameObject();
		int GetID() const { return m_id; }
		int GetParentID() const { return parent != nullptr ? parent->GetID() : 0; }
		void SetID(uint32_t value) { m_id = value; }
		//bool isEnabled = true;
		void CopyFlags(const GameObject& other) { flags = other.flags; }
	private:
		uint32_t m_id;

		std::vector<Component*> components;
		//static std::set<string> usedNames;
		void Init(uint32_t id);
		int seperateNumberFromString(string& name)
		{
			string number;
			for (int i = name.length(); i > 0; i--)
			{
				//cout << name << endl;
				if (isdigit(name[name.length() - 1]))
				{
					number = name[name.length() - 1] + number;
					name.erase(name.length() - 1);
				}
				else
				{
					number = '0' + number;
					return stoi(number);
				}
			}
		}
	public:
		void Start();
		void Update();
		void UpdateTransforms();
		/*template<class T>*/
		void AddComponent(Component* c)
		{
			// Check component is Transform (only 1 can exist & it is created on initialisation)
			if (dynamic_cast<TransformComponent*>(c) != nullptr) {
				// Reassign transform variables
				TransformComponent* newTransform = dynamic_cast<TransformComponent*>(c);
				TransformComponent* foundCom = GetComponent<TransformComponent>();
				foundCom->AssignNewValues(newTransform->m_xPos, newTransform->m_yPos, newTransform->m_xScale, newTransform->m_yScale, newTransform->m_rotation);
			}
			else {
				c->SetOwner(this);
				components.push_back(c);
			}
		}

		GameObject* Find(string name);
		void AddChild(GameObject* newChild) {
			// Assign parent (Child is set in SetParent() Function)
			newChild->SetParent(this);
		}
		bool RemoveChild(string name);

		GameObject* GetChildByIndex(int index)
		{
			if (index < 0 || index >= children.size())
				return nullptr;
			return children[index];
		}

		template<class T>
		T* GetComponent(/*const T& comp*/)
		{
			for (auto componentAuto : components)
			{
				Component* component = componentAuto;
				T* specificComponent = dynamic_cast<T*>(component);
				if (specificComponent != nullptr)
				{
					return specificComponent;
				}
			}
			return nullptr;
		}

		//bool ExcludeComponent(Component* comp);

		bool RemoveComponent(Component* comp);
		std::vector<Component*> GetComponents();

		void SetParent(GameObject* parent);
		GameObject* GetParent();
		void SetChild(GameObject* child);
		std::vector<GameObject*> GetChildren();

		template<class T>
		T* GetComponentInParent()
		{
			if (parent != nullptr)
			{
				Component* component = parent->GetComponent<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					return component;
				}

				component = parent->GetComponentInParent<T>();
				if (dynamic_cast<T*>(component))
				{
					return component;
				}
			}
			return nullptr;
		}

		template<class T>
		std::vector<T*> GetComponentsInParent()
		{
			std::vector<Component*> parentsComponents;

			if (parent != nullptr)
			{
				Component* component = parent->GetComponent<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					parentsComponents.push_back(component);
				}

				component = parent->GetComponentInParent<T>();
				if (dynamic_cast<T*>(component))
				{
					parentsComponents.push_back(component);
				}
			}
			return parentsComponents;
		}

		template<class T>
		T* GetComponentInChild()
		{
			for (auto gameObjectAuto : children)
			{
				Component* component = gameObjectAuto->GetComponent<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					return component;
				}

				component = gameObjectAuto->GetComponentInChild<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					return component;
				}
			}
			return nullptr;
		}

		template<class T>
		std::vector<T*> GetComponentsInChild()
		{
			std::vector<Component*> childsComponents;

			for (auto gameObjectAuto : children)
			{
				Component* component = gameObjectAuto->GetComponent<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					childsComponents.push_back(component);
				}

				component = gameObjectAuto->GetComponentInChild<T>();
				if (dynamic_cast<T*>(component) != nullptr)
				{
					childsComponents.push_back(component);
				}
			}
			return childsComponents;
		}
	};
}