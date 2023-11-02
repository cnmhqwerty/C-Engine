#include "PhysicsWorld.h"

namespace Physics
{
	void PhysicsWorld()
	{
		//Create Physics World
		b2Vec2 gravity(0, -9.8f);
		b2World testWorld(gravity);

		//Create Ground Box
		b2BodyDef groundBodyDef;
		groundBodyDef.position.Set(0.0f, 0.0f);
		b2Body* groundBody = testWorld.CreateBody(&groundBodyDef);
		b2PolygonShape groundBox;
		groundBox.SetAsBox(10.0f, 10.0f);
		groundBody->CreateFixture(&groundBox, 0.0f);

		//Create a Dynamic Body
		b2BodyDef bodyDef;
		bodyDef.type = b2_dynamicBody;
		bodyDef.position.Set(0.0f, 10.0f);
		b2Body* body = testWorld.CreateBody(&bodyDef);
		b2PolygonShape dynamicBox;
		dynamicBox.SetAsBox(1.0f, 1.0f);
		b2FixtureDef fixtureDef;
		fixtureDef.shape = &dynamicBox;
		fixtureDef.density = 1.0f;
		fixtureDef.friction = 0.3f;
		body->CreateFixture(&fixtureDef);
	}
}