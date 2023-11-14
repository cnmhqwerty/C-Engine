#pragma once
#include <string>

using namespace std;
namespace Runtime
{
	class GameObject;

	class Component
	{
	public:
		GameObject* owner;
		Component() :owner(nullptr) {}

		virtual void Start() = 0;
		virtual void Update(float deltaTime) = 0;
		void SetOwner(GameObject* owner)
		{
			this->owner = owner;
		}
	};

	
	
	
	
	
	
	
	
	
	
	class TestComponent : public Component
	{
	public:
		TestComponent() : Component() {}
		virtual void Start() override{}
		virtual void Update(float deltaTime) override{}
	};
}

