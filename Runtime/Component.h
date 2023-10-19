#pragma once
#include <string>
class GameObject;
using namespace std;
namespace Runtime
{
	class Component
	{
	protected:
		string name;
		GameObject& owner;
		virtual void Update() = 0;
	public:
		Component(GameObject &owner) :owner(owner) {}

	};
}

