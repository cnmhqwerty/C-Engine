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
		static EventType queue[MAX_QUEUE];

	public:
		static void init() 
		{
			head = 0;
			tail = 0;
		}
		
		static void AppendEvent(EventType Event) 
		{
			//Sets tail equal to passed event and moves along
			queue[tail] = Event;
			tail++;
			//loops tail when reached end of queue
			if (tail >= MAX_QUEUE) 
			{
				tail = 0;
			}
		}

		static void ReadEvent() 
		{
			//Code for reading and sending data away here

			RemoveEvent();
		}

		static void RemoveEvent()
		{
			//Moving head along effectivly deletes because all data is overwritten when tails moves to it
			head++;
			//loops head when reached end of queue
			if (head >= MAX_QUEUE)
			{
				head = 0;
			}
		}
	};
}