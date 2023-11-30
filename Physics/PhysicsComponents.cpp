#include "Physics.h"
#include "../Runtime/GameObject.h"
#include "../Runtime/TransformComponent.h"

namespace Physics
{
	void RigidbodyComponent::Start()
	{
		RigidbodySetup(mass);
	}

	void RigidbodyComponent::Update()
	{
		//Update object position
		if (tr != nullptr)
		{
			tr->AssignNewValues(rigidBody->GetPosition().x, rigidBody->GetPosition().y, 1, 1, 0);
		}
	}

	//Setup
	void RigidbodyComponent::RigidbodySetup(float mMass)
	{
		///Rigidbody setup
		//Get Box2D
		rigidBody = owner->GetComponent<Box2dComponent>()->box2dBody;

		//Apply mass
		b2Fixture* fixture; // this is uninitialized. I commented the following line out so the code would compile. Don't push code that doesn't compile to main - HL
		//fixture->SetDensity(mass);
		rigidBody->ResetMassData();

		// get transform component
		tr = owner->GetComponent<Runtime::TransformComponent>();
	}
}