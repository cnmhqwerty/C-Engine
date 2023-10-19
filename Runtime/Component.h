#pragma once
#include <string>
using namespace std;
namespace Runtime
{
	class Component
	{
	protected:
		string name;
		private Object& owner;
		virtual void Update() = 0;
	public:
		Component(&Object owner) :owner(owner) {}

	};
}

