#pragma once
#include <string>
#include "Flaggable.h"

using namespace std;
namespace Runtime
{
	class GameObject;

	class Component : public Flaggable
	{
	protected:
		uint32_t ownerID;
	public:
		GameObject* owner;
		Component() :owner(nullptr), ownerID(0) {}
		Component(uint32_t ownID) :owner(nullptr), ownerID(ownID) {}
		//bool isEnabled = true;
		bool isVisible() {}

		virtual void Start() = 0;
		virtual void Update() = 0;
		uint32_t GetOwnerID() const { return ownerID; }
		void SetOwner(GameObject* owner)
		{
			this->owner = owner;
		}
		virtual Component* DuplicateComponent(uint32_t newID) = 0;
	};
}

