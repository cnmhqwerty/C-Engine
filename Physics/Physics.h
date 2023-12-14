#pragma once

#include <stdio.h>
#include <iostream>

#include <fstream>
#include <sstream>
#include "../Runtime/Component.h"
#include "../Runtime/TransformComponent.h"
#include "../Runtime/HierachyManager.h"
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


	// HL these need to be in a class, rather than global
	extern b2Vec2 gravity;
	extern b2World myWorld;

	extern b2BodyDef myBodyDef;
	extern b2Body* myBody;

	constexpr float physScale = 0.025f;
	constexpr float invPhysScale = 1.0f / physScale;

	class Box2dComponent : public Runtime::Component
	{
	public:
		//Member variables
		b2BodyDef myBodyDef;
		bool m_contacting = false;
		b2Body* box2dBody;
		bool updateComponent = false;

		//Inspector variables
		float posX = 0;
		float posY = 0;
		bool dynamic = true;
		//enum bodyType{staticBody, dynamicBody, kinimaticBody};
		float width = 0;
		float height = 0;

		Runtime::TransformComponent* tr;

	public:
		Box2dComponent(float width, float height, bool dynamic) : Runtime::Component(), width(width), height(height), dynamic(dynamic) {}
		//Box2dComponent(float width, float height, enum bodyType) : Runtime::Component(), width(width), height(height), dynamic(dynamic) {}
		//Initialise blank voids
		virtual void Start() override; 
		virtual void Update() override;
		virtual Runtime::Component* DuplicateComponent(uint32_t newID) override;
		//Shape functions
		void CreateShape(float x, float y, bool dyn, float w, float h, float angle);
		//Contact functions
		void startContact() { m_contacting = true; }
		void endContact() { m_contacting = false; }
		void ApplyImpulse(float x, float y);
		void SetPosition(float x, float y);
		/*void SetSize(float w, float h) { width = w; height = h; }
		float GetWidth() { return width; }
		float GetWidth() { return height; }*/
		void SetVelocity(float x, float y);

		~Box2dComponent()
		{
		myBody->GetWorld()->DestroyBody(myBody);
		}
	};	

	class MyContactListener :public b2ContactListener
	{
		void BeginContact(b2Contact* contact)
		{
#if 0
			//Get colliders
			void* bodyUserDataA = static_cast<Box2dComponent*>(contact->GetFixtureA()->GetBody());
			void* bodyUserDataB = static_cast<Box2dComponent*>(contact->GetFixtureA()->GetBody());
			
			//Trigger events
			Runtime :: EngineRuntime :: GetEventQueue()->CreateCollisionEvent(bodyUserDataA->owner,bodyUserDataB->owner,true);
			Runtime :: EngineRuntime :: GetEventQueue()->CreateCollisionEvent(bodyUserDataB->owner,bodyUserDataA->owner,true);
#endif
		}

		void EndContact(b2Contact* contact)
		{
#if 0
			//Get colliders
			void* bodyUserDataA = static_cast<Box2dComponent*>(contact->GetFixtureA()->GetBody());
			void* bodyUserDataB = static_cast<Box2dComponent*>(contact->GetFixtureA()->GetBody());
			
			//Trigger events
			Runtime :: EngineRuntime :: GetEventQueue()->CreateCollisionEvent(bodyUserDataA->owner,bodyUserDataB->owner,false);
			Runtime :: EngineRuntime :: GetEventQueue()->CreateCollisionEvent(bodyUserDataB->owner,bodyUserDataA->owner,false);
#endif
		}
	};

	class RigidbodyComponent : public Runtime::Component
	{
	public:
		//Member variables
		b2Body* rigidBody;
		Runtime::TransformComponent *tr = nullptr;
		//Inspector variables
		float mass;

	public:

		virtual void Start();
		virtual void Update();
		virtual void Duplicate() {} // needs implementing
		//Setup
		void RigidbodySetup(float mMass);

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
		void ToggleRotation(bool rotate) {
			rigidBody->SetFixedRotation(rotate);
		}


	};

	class PhysicsManager {
		MyContactListener myContactListenerInstance;
	public:
		void Start();
		void Update();
	};


}