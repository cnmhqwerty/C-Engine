#pragma once
#include <fstream>
#include <sstream>
#include "../Runtime/Component.h"
#include "../Runtime/HierachyManager.h"

#include "Physics.h"

#include <b2_world.h>
#include <b2_body.h>
#include <b2_polygon_shape.h>
#include <b2_fixture.h>
#include <b2_circle_shape.h>
#include <b2_contact.h>
#include <b2_contact_manager.h>
#include <b2_settings.h>

namespace Physics
{
	//b2Vec2 gravity(0.0f, 0.0f);
	//b2World myWorld(gravity);
	////

	//class PhysicsManager {
	//	void Start() {
	//		//Create physics world
	//		b2BodyDef groundBodyDef;
	//		groundBodyDef.position.Set(0.0f, -10.0f);
	//		b2Body* groundBody = myWorld.CreateBody(&groundBodyDef);
	//		b2PolygonShape groundBox;
	//		groundBox.SetAsBox(50.0f, 10.0f);
	//		groundBody->CreateFixture(&groundBox, 0.0f);

	//		//Draw Walls
	//	//Static body
	//		b2BodyDef myBodyDef;
	//		myBodyDef.type = b2_staticBody;
	//		myBodyDef.position.Set(0, 0);
	//		b2Body* staticBody = myWorld.CreateBody(&myBodyDef);

	//		b2PolygonShape polygonShape;

	//		//Fixture definition
	//		b2FixtureDef myFixtureDef;
	//		myFixtureDef.shape = &polygonShape;

	//		//Add walls
	//		polygonShape.SetAsBox(20, 1, b2Vec2(0, 0), 0);//bottom wall
	//		staticBody->CreateFixture(&myFixtureDef);
	//	}

	//	void Update() {
	//		//Run collision checks here -->
	//		b2ContactListener myContactListenerInstance;
	//		myWorld.SetContactListener(&myContactListenerInstance);		    
	//	}
	//};

	//class Box2dComponent : public Runtime::Component
	//{
	//public:
	//	//Member variables
	//	b2BodyDef myBodyDef;
	//	bool m_contacting;
	//	b2Body* myBody;

	//public:
	//	Box2dComponent(float posX, float posY, bool dynamic, float width, float height)
	//	{
	//		m_contacting = false;

	//		myBodyDef.type = (dynamic) ? b2_dynamicBody : b2_staticBody;
	//		myBodyDef.position.Set(posX, posY);
	//		myBodyDef.angle = 0;

	//		myBody = myWorld.CreateBody(&myBodyDef);

	//		//Shape types
	//		//Box
	//		b2PolygonShape shapeBox;
	//		shapeBox.SetAsBox(height, width);
	//		//Circle
	//		b2CircleShape shapeCircle;
	//		shapeCircle.m_p.Set(0, 0);
	//		shapeCircle.m_radius = width;

	//		//Fixture
	//		b2FixtureDef boxFixtureDef;
	//		if (height == 0) boxFixtureDef.shape = &shapeCircle;
	//		else boxFixtureDef.shape = &shapeBox;
	//		boxFixtureDef.density = 1;
	//		myBody->CreateFixture(&boxFixtureDef);

	//		myBody->GetUserData();			
	//	}		

	//	//Initialise blank voids
	//	virtual void Start() override; 
	//	virtual void Update() override; 

	//	//Contact functions
	//	void startContact() { m_contacting = true; }
	//	void endContact() { m_contacting = false; }
	//};

	//class MyContactListener :public b2ContactListener
	//{
	//	void BeginContact(b2Contact* contact)
	//	{
	//		void* bodyUserData = contact->GetFixtureA()->GetBody();
	//		if(bodyUserData)
	//		{
	//			static_cast<Box2dComponent*>(bodyUserData)->startContact();
	//		}

	//		bodyUserData = contact->GetFixtureB()->GetBody();
	//		if (bodyUserData)
	//		{
	//			static_cast<Box2dComponent*>(bodyUserData)->startContact();
	//		}
	//	}

	//	void EndContact(b2Contact* contact) 
	//	{		
	//		void* bodyUserData = contact->GetFixtureA()->GetBody();
	//		if (bodyUserData)
	//			static_cast<Box2dComponent*>(bodyUserData)->endContact();

	//		bodyUserData = contact->GetFixtureB()->GetBody();
	//		if (bodyUserData)
	//			static_cast<Box2dComponent*>(bodyUserData)->endContact();
	//	}
	//};

	//class RigidbodyComponent : public Runtime::Component
	//{
	//public:
	//	//Member variables
	//	b2Body* box2dBody;


	//public:
	//	RigidbodyComponent(float mass)
	//	{
	//		//Get Box2D
	//		box2dBody = owner->GetComponent<Box2dComponent>()->myBody;
	//		
	//		//Apply mass
	//		b2Fixture* fixture;
	//		fixture->SetDensity(mass);			
	//		box2dBody->ResetMassData();
	//	}		

	//	virtual void Start() override {

	//	}
	//	
	//	virtual void Update() override {

	//	}

	//	//Physics functions
	//	void AddForce(float force, float angle) {
	//		box2dBody->ApplyForce(b2Vec2(force*cos(angle),force*sin(angle)), box2dBody->GetWorldCenter(), true);
	//	}

	//	void ApplyImpulse(float impulse, float angle) {
	//		float force = box2dBody->GetMass() * impulse;
	//		box2dBody->ApplyLinearImpulse( b2Vec2(force*cos(angle),force*sin(angle)), box2dBody->GetWorldCenter(), true);
	//	}

	//	void SetVelocity(float velocityX, float velocityY) {
	//		b2Vec2 vel = box2dBody->GetLinearVelocity();
	//		vel.x = velocityX;
	//		vel.y = velocityY;
	//	}
	//};
}