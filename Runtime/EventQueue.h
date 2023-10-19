#pragma once
#include "Event.h"

namespace Runtime
{
	class EventQueue
	{
	private:
		static int head;
		static int tail;
		static const int MAX_QUEUE = 16;
		static EventNode queue[MAX_QUEUE];

	public:
		static void init() 
		{
			head = 0;
			tail = 0;
		}

	
	};
}