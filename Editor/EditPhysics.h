#pragma once
#include "EditVariables.h"
#include <iostream>

using namespace std;

namespace Editor 
{
	class PhysicsValues;
	class EditVariables;
	class EditPhysics
	{
	public:
		EditPhysics(PhysicsValues& values, EditVariables& inputBox, EditVariables& inputBox2);
		virtual ~EditPhysics();
	};
}