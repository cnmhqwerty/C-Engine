#pragma once
#include "Event.h"

namespace Runtime
{
	class EventQueue
	{
	private:
		int head;
		int tail;
		static const int MAX_QUEUE = 16;
		Event* queue[MAX_QUEUE];

	public:
		EventQueue();
		virtual ~EventQueue();

		void init() 
		{
			head = 0;
			tail = 0;
		}
		
		void CreateNewEvent(EventType _eventType, uint32_t payload[]);

		void AppendEvent(Event* Event); 

		void RemoveEvent();

		void ReadEvent();
	};
}