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
		// need to get the fixture def from somewhere
		rigidBody->ResetMassData();

		// get transform component
		tr = owner->GetComponent<Runtime::TransformComponent>();
	}


	//Initialise blank voids
	void Box2dComponent::Start()
	{
		// find the transform component
		tr = owner->GetComponent<Runtime::TransformComponent>();
		if (tr != nullptr)
		{
			//Initialise physics shape
			CreateShape(tr->m_xPos, tr->m_yPos, dynamic, width*tr->m_xScale, height*tr->m_yScale);
			// TODO: deal with rotation
		}
	}

	void Box2dComponent::Update()
	{
		// get the position out of the transform and update the transform component
		tr->m_xPos = box2dBody->GetPosition().x;
		tr->m_yPos = box2dBody->GetPosition().y;
	}


	//Shape functions
	void Box2dComponent::CreateShape(float x, float y, bool dyn, float w, float h) 
	{
		///Create shape
		//Body type
		myBodyDef.type = (dyn) ? b2_dynamicBody : b2_staticBody;
		myBodyDef.position.Set(x, y);
		myBodyDef.angle = 0;

		box2dBody = myWorld.CreateBody(&myBodyDef);

		///Shape types
		//Box
		b2PolygonShape shapeBox;
		shapeBox.SetAsBox(w, h);
		//Circle
		b2CircleShape shapeCircle;
		shapeCircle.m_p.Set(0, 0);
		shapeCircle.m_radius = w;

		//Fixture
		b2FixtureDef boxFixtureDef;
		boxFixtureDef.restitution = 0.9f;
		if (h == 0) boxFixtureDef.shape = &shapeCircle;
		else boxFixtureDef.shape = &shapeBox;
		boxFixtureDef.density = 1;
		boxFixtureDef.isSensor = false;
		box2dBody->CreateFixture(&boxFixtureDef);
		box2dBody->GetUserData();
	}
}