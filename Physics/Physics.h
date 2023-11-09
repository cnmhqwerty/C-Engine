#pragma once

#include <stdio.h>
#include <iostream>

// main header file for the physics library which exposes the API for the physics system
namespace Physics
{
	void PhysicsHello(); // placeholder
	void PhysicsWorld();
	void CreateShape(float posX, float posY, bool dynamic, float width, float height);
}