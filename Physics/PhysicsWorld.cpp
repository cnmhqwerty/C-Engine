#include "PhysicsWorld.h"
#include <b2_world.h>

namespace Physics
{
	void PhysicsWorld()
	{
		b2Vec2 gravity(0, -9.8);

		b2World* myWorld = new b2World(gravity);
	}
}