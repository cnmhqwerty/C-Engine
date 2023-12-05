#include "stdafx.h"
#include "Physics.h"

namespace Physics
{
	void PhysicsManager::Start() {
		//Create physics world
#if 0 // this is a particular set of objects - we will get object definitions from the components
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
#endif
		//Run collision checks here --> // HL - I'm guesssing we only need to register this once? also it needs to be something persistent, not a local variable
		myWorld.SetContactListener(&myContactListenerInstance);
	}

	void PhysicsManager::Update() {

		// step the world
		myWorld.Step(1.0f / 60.0f, 1, 1); // to do - find out sensible defaults for the iteration counts
	}

}