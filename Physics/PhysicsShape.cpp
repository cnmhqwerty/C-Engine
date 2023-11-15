#include "Physics.h"

#include <b2_world.h>
#include <b2_body.h>
#include <b2_polygon_shape.h>
#include <b2_fixture.h>

namespace Physics
{
	void CreateBox(float height, float width, float posX, float posY )
	{
		b2BodyDef myBodyDef;
		myBodyDef.type = b2_dynamicBody;
		myBodyDef.position.Set(posX, posY);
		myBodyDef.angle = 0;

		//b2Body* dynamicBody = myWorld.CreateBody(&myBodyDef);

		b2PolygonShape boxShape;
		boxShape.SetAsBox(height, width);

		b2FixtureDef boxFixtureDef;
		boxFixtureDef.shape = &boxShape;
		boxFixtureDef.density = 1;
		//dynamicBody->CreateFixture(&boxFixtureDef);
	}
}