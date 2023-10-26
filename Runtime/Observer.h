#pragma once
#include "Event.h"

namespace Runtime
{
	class Observer
	{
	public:
		virtual ~Observer() {}
		virtual void onNotify(Event event) = 0;
	};
}