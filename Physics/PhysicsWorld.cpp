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
	//Create Physics World
	b2Vec2 gravity(0.0f, 0.0f);
	b2World myWorld(gravity);

	MyContactListener myContactListenerInstance;

	class CreateShape
	{
	public:
		//member variables
		b2BodyDef myBodyDef;
		bool m_contacting;
		//User data
		b2BodyUserData& GetUserData();			
		b2BodyUserData m_userData;		

	inline b2BodyUserData& b2Body::GetUserData() {
		return m_userData;
	}

	struct B2_API b2BodyUserData {
		b2BodyUserData() {
			//Insert body info here
			Vector2 position = myBodyDef.position;
		}
	}

	public:
		CreateShape(float posX, float posY, bool dynamic, float width, float height)
		{
			m_contacting = false;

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
			shapeCircle.m_p.Set(0, 0);
			shapeCircle.m_radius = width;

			//Fixture
			b2FixtureDef boxFixtureDef;
			if (height == 0) boxFixtureDef.shape = &shapeCircle;
			else boxFixtureDef.shape = &shapeBox;
			boxFixtureDef.density = 1;
			myBody->CreateFixture(&boxFixtureDef);
			
		}
		~CreateShape() {}

		void startContact() { m_contacting = true; }
		void endContact() { m_contacting = false; }
	};

	void PhysicsWorld()
	{	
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

		//myWorld->SetContactListener(&myContactListenerInstance);
	}		

	class MyContactListener :public b2ContactListener
	{
		void BeginContact(b2Contact* contact)
		{
			void* bodyUserData = contact->GetFixtureA()->GetBody();
			/*if(bodyUserData)
			{
				static_cast<CreateShape*>(bodyUserData)->startContact();
			}

			bodyUserData = contact->GetFixtureB()->GetBody();
			if (bodyUserData)
			{
				static_cast<CreateShape*>(bodyUserData)->startContact();
			}*/
		}

		void EndContact(b2Contact* contact) 
		{

			//check if fixture A was a ball
			//void* bodyUserData = contact->GetFixtureA()->GetBody();
			//if (bodyUserData)
			//	static_cast<CreateShape*>(bodyUserData)->endContact();

			////check if fixture B was a ball
			//bodyUserData = contact->GetFixtureB()->GetBody();
			//if (bodyUserData)
			//	static_cast<CreateShape*>(bodyUserData)->endContact();
		}
	};
}