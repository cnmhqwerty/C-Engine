#pragma once
#include "EditVariables.h"
#include <iostream>

using namespace std;

namespace Editor 
{
	class PhysicsValues;
	class EditVariables;
	class PhysicsEdit
	{
	public:
		PhysicsEdit(PhysicsValues& values, EditVariables& inputBox);
		virtual ~PhysicsEdit();
	};
}