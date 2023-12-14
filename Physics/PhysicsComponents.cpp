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
			CreateShape(tr->m_xPos*physScale, tr->m_yPos*physScale, dynamic, width*tr->m_xScale*physScale, height*tr->m_yScale*physScale, tr->m_rotation);
			// TODO: deal with rotation
		}
	}

	void Box2dComponent::Update()
	{
		if (box2dBody == NULL) { return; }
		// get the position out of the transform and update the transform component	
		tr->m_xPos = box2dBody->GetPosition().x * invPhysScale;
		tr->m_yPos = box2dBody->GetPosition().y * invPhysScale;
		tr->m_rotation = box2dBody->GetAngle() * 180.0f / 3.1415926f;
	}

	void Box2dComponent::SetPosition( float x, float y )
	{
		b2Vec2 pos;
		pos.Set(x*physScale, y*physScale);
		box2dBody->SetTransform(pos, box2dBody->GetAngle());
	}

	void Box2dComponent::SetVelocity(float x, float y)
	{
		b2Vec2 vel;
		vel.Set(x, y);
		box2dBody->SetLinearVelocity(vel);
	}

	//Shape functions
	void Box2dComponent::CreateShape(float x, float y, bool dyn, float w, float h, float angle) 
	{
		///Create shape
		//Body type
		myBodyDef.type = (dyn) ? b2_dynamicBody : b2_staticBody;
		myBodyDef.position.Set(x, y);
		myBodyDef.angle = angle * 3.1415926f / 180.0f;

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
		boxFixtureDef.restitution = 0.3f;
		if (h == 0) boxFixtureDef.shape = &shapeCircle;
		else boxFixtureDef.shape = &shapeBox;
		boxFixtureDef.density = 1;
		boxFixtureDef.isSensor = false;
		box2dBody->CreateFixture(&boxFixtureDef);
		box2dBody->GetUserData().pointer = (uintptr_t)this;
	}

	void Box2dComponent::ApplyImpulse(float x, float y) {
		box2dBody->ApplyLinearImpulse(b2Vec2(x, y), box2dBody->GetWorldCenter(), true);
	}

	Runtime::Component* Box2dComponent::DuplicateComponent(uint32_t newID)
	{
		Box2dComponent* newComp = new Box2dComponent(newID, width, height, dynamic);
		return static_cast<Runtime::Component*>(newComp);
	}

}