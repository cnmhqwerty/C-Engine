#pragma once
#include <string>

using namespace std;
namespace Runtime
{
	class GameObject;

	class Component
	{
	protected:
		uint32_t ownerID;
	public:
		GameObject* owner;
		Component() :owner(nullptr), ownerID(0) {}
		Component(uint32_t ownID) :owner(nullptr), ownerID(ownID) {}

		virtual void Start() = 0;
		virtual void Update() = 0;
		uint32_t GetOwnerID() const { return ownerID; }
		void SetOwner(GameObject* owner)
		{
			this->owner = owner;
		}
	};

	
	
	
	
	
	
	
	
	
	
	class TestComponent : public Component
	{
	public:
		TestComponent() : Component() {}
		void Start() {}
		void Update() {}
	};
}

