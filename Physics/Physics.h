#pragma once

#include <stdio.h>
#include <iostream>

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

// main header file for the physics library which exposes the API for the physics system
namespace Physics
{	
	//void PhysicsWorld();
	//void CreateShape(float posX, float posY, bool dynamic, float width, float height);

	b2Vec2 gravity(0.0f, 0.0f);
	b2World myWorld(gravity);

	b2BodyDef myBodyDef;
	b2Body* myBody;	

	class PhysicsManager {
		void Start() {
			//Create physics world
			b2BodyDef groundBodyDef;
			groundBodyDef.position.Set(0.0f, -10.0f);
			b2Body* groundBody = myWorld.CreateBody(&groundBodyDef);
			b2PolygonShape groundBox;
			groundBox.SetAsBox(50.0f, 10.0f);
			groundBody->CreateFixture(&groundBox, 0.0f);

			//Draw Walls
		//Static body
			b2BodyDef myBodyDef;
			myBodyDef.type = b2_staticBody;
			myBodyDef.position.Set(0, 0);
			b2Body* staticBody = myWorld.CreateBody(&myBodyDef);

			b2PolygonShape polygonShape;

			//Fixture definition
			b2FixtureDef myFixtureDef;
			myFixtureDef.shape = &polygonShape;

			//Add walls
			polygonShape.SetAsBox(20, 1, b2Vec2(0, 0), 0);//bottom wall
			staticBody->CreateFixture(&myFixtureDef);
		}

		void Update() {
			//Run collision checks here -->
			b2ContactListener myContactListenerInstance;
			myWorld.SetContactListener(&myContactListenerInstance);
		}
	};

	class Box2dComponent : public Runtime::Component
	{
	public:
		//Member variables
		b2BodyDef myBodyDef;
		bool m_contacting = false;
		b2Body* box2dBody;
		bool updateComponent = false;

		//Generic vars
		float g_posX = 0;
		float g_posY = 0;
		bool g_dynamic = true;
		float g_width = 0;
		float g_height = 0;

		//Inspector variables (CHLOE HERE)
		float posX = 0;
		float posY = 0;
		bool dynamic = true;
		float width = 0;
		float height = 0;

	public:
		

		//Initialise blank voids
		virtual void Start() override {
			//Initialise generic shape
			CreateShape(posX,posY,dynamic,width,height);
		}
		virtual void Update() override {
			//Check if variables updated
			if ((g_posX != posX) || (g_posY != posY) || (g_dynamic != dynamic) || (g_width != width) || (g_height != height)) {
				//Vars changed 
				updateComponent = true;
				//Update gen vars
				g_posX = posX;
				g_posY = posY;
				g_dynamic = dynamic;
				g_width = width;
				g_height = height;
			}

			//Update box 2d
			if (updateComponent) {
				updateComponent = false;

				//Deconstruct box2d component -->
				DeconstructShape();

				//Create new shape
				CreateShape(posX,posY,dynamic,width,height);
				
			}
		}

		//Shape functions
		void CreateShape(float x, float y, bool dyn, float w, float h) {
			///Create shape
			//Body type
			myBodyDef.type = (dyn) ? b2_dynamicBody : b2_staticBody;
			myBodyDef.position.Set(x, y);
			myBodyDef.angle = 0;

			box2dBody = myWorld.CreateBody(&myBodyDef);

			///Shape types
			//Box
			b2PolygonShape shapeBox;
			shapeBox.SetAsBox(h, w);
			//Circle
			b2CircleShape shapeCircle;
			shapeCircle.m_p.Set(0, 0);
			shapeCircle.m_radius = w;

			//Fixture
			b2FixtureDef boxFixtureDef;
			if (h == 0) boxFixtureDef.shape = &shapeCircle;
			else boxFixtureDef.shape = &shapeBox;
			boxFixtureDef.density = 1;
			box2dBody->CreateFixture(&boxFixtureDef);

			box2dBody->GetUserData();
		}

		void DeconstructShape() {

		}

		//Contact functions
		void startContact() { m_contacting = true; }
		void endContact() { m_contacting = false; }
	};	

	class MyContactListener :public b2ContactListener
	{
		void BeginContact(b2Contact* contact)
		{
			void* bodyUserData = contact->GetFixtureA()->GetBody();
			if (bodyUserData)
			{
				static_cast<Box2dComponent*>(bodyUserData)->startContact();
			}

			bodyUserData = contact->GetFixtureB()->GetBody();
			if (bodyUserData)
			{
				static_cast<Box2dComponent*>(bodyUserData)->startContact();
			}
		}

		void EndContact(b2Contact* contact)
		{
			void* bodyUserData = contact->GetFixtureA()->GetBody();
			if (bodyUserData)
				static_cast<Box2dComponent*>(bodyUserData)->endContact();

			bodyUserData = contact->GetFixtureB()->GetBody();
			if (bodyUserData)
				static_cast<Box2dComponent*>(bodyUserData)->endContact();
		}
	};

	class RigidbodyComponent : public Runtime::Component
	{
	public:
		//Member variables
		b2Body* rigidBody;
		Runtime::TransformComponent *tr = nullptr;

	public:
		RigidbodyComponent(float mass)
		{
			//Get Box2D
			rigidBody = owner->GetComponent<Box2dComponent>()->box2dBody;

			//Apply mass
			b2Fixture* fixture;
			fixture->SetDensity(mass);
			rigidBody->ResetMassData();

			// get transform component
			tr = owner->GetComponent<Runtime::TransformComponent>();
		}

		virtual void Start() override {

		}

		virtual void Update() override {
			//Update object position
			if ( tr != nullptr )
			{
				tr->AssignNewValues(rigidBody->GetPosition().x, rigidBody->GetPosition().y, 1, 1, 0);
			}
		}

		//Physics functions
		void AddForce(float force, float angle) {
			rigidBody->ApplyForce(b2Vec2(force * cos(angle), force * sin(angle)), rigidBody->GetWorldCenter(), true);
		}

		void ApplyImpulse(float impulse, float angle) {
			float force = rigidBody->GetMass() * impulse;
			rigidBody->ApplyLinearImpulse(b2Vec2(force * cos(angle), force * sin(angle)), rigidBody->GetWorldCenter(), true);
		}

		void SetVelocity(float velocityX, float velocityY) {
			b2Vec2 vel = rigidBody->GetLinearVelocity();
			vel.x = velocityX;
			vel.y = velocityY;
		}

		void TransformObject(float transformX, float transformY) {
			rigidBody->SetTransform( b2Vec2(transformX,transformY), 0 );
		}

		//Rotation and constraints go here -->



	};
}