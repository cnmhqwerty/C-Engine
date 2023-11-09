#include "Physics.h"

#include <b2_world.h>
#include <b2_body.h>
#include <b2_polygon_shape.h>
#include <b2_fixture.h>
#include <b2_circle_shape.h>

namespace Physics
{
	//Create Physics World
	b2Vec2 gravity(0.0f, -9.8f);
	b2World myWorld(gravity);

	void PhysicsWorld()
	{	
		////Create Ground Box
		//b2BodyDef groundBodyDef;
		//groundBodyDef.position.Set(0.0f, -10.0f);
		//b2Body* groundBody = myWorld.CreateBody(&groundBodyDef);
		//b2PolygonShape groundBox;
		//groundBox.SetAsBox(50.0f, 10.0f);
		//groundBody->CreateFixture(&groundBox, 0.0f);

		////Create a Dynamic Body
		//b2BodyDef bodyDef;
		//bodyDef.type = b2_dynamicBody;
		//bodyDef.position.Set(0.0f, 4.0f);
		//b2Body* body = myWorld.CreateBody(&bodyDef);
		//b2PolygonShape dynamicBox;
		//dynamicBox.SetAsBox(1.0f, 1.0f);
		//b2FixtureDef fixtureDef;
		//fixtureDef.shape = &dynamicBox;
		//fixtureDef.density = 1.0f;
		//fixtureDef.friction = 0.3f;
		//body->CreateFixture(&fixtureDef);

		////Simulate Physics World
		//float timeStep = 1.0f / 60.0f;
		//int32 velocityIterations = 6;
		//int32 positionIterations = 2;

		//for (int32 i = 0; i < 60; ++i)
		//{
		//	myWorld.Step(timeStep, velocityIterations, positionIterations);
		//	b2Vec2 position = body->GetPosition();
		//	float angle = body->GetAngle();
		//	std::cout << "%4.2f %4.2f %4.2f\n" << position.x << position.y << angle << std::endl;
		//}

		//Draw Walls
		//Static body
		b2BodyDef myBodyDef;
		myBodyDef.type = b2_staticBody;
		myBodyDef.position.Set(0, 0);
		b2Body* staticBody = myWorld.CreateBody(&myBodyDef);

		//Shape defitnition
		b2PolygonShape polygonShape;

		//Fixture definition
		b2FixtureDef myFixtureDef;
		myFixtureDef.shape = &polygonShape;

		//Add walls
		polygonShape.SetAsBox(20, 1, b2Vec2(0, 0), 0);//ground
		staticBody->CreateFixture(&myFixtureDef);
		polygonShape.SetAsBox(20, 1, b2Vec2(0, 40), 0);//ceiling
		staticBody->CreateFixture(&myFixtureDef);
		polygonShape.SetAsBox(1, 20, b2Vec2(-20, 20), 0);//left wall
		staticBody->CreateFixture(&myFixtureDef);
		polygonShape.SetAsBox(1, 20, b2Vec2(20, 20), 0);//right wall
		staticBody->CreateFixture(&myFixtureDef);		
	}

	void CreateShape(float posX, float posY, bool dynamic, float width, float height = 0)
	{
		//Body type
		b2BodyDef myBodyDef;
		myBodyDef.type = (dynamic) ? b2_dynamicBody : b2_staticBody;
		myBodyDef.position.Set(posX, posY);
		myBodyDef.angle = 0;

		b2Body* myBody = myWorld.CreateBody(&myBodyDef);

		//Shape types
		//Box
		b2PolygonShape shapeBox;
		shapeBox.SetAsBox(height, width);
		//Circle
		b2CircleShape shapeCircle;
		shapeCircle.m_p.Set(posX, posY);
		shapeCircle.m_radius = width;

		//Fixture
		b2FixtureDef boxFixtureDef;
		if (height == 0) boxFixtureDef.shape = &shapeCircle;
		else boxFixtureDef.shape = &shapeBox;
		boxFixtureDef.density = 1;
		myBody->CreateFixture(&boxFixtureDef);
	}
}