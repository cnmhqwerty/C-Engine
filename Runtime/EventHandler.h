#pragma once
#include "Event.h"
#include <iostream>
#include <list>

namespace Runtime {
	class EventHandler {
	public:
		EventHandler();
		virtual ~EventHandler() = 0;

		void AddEvent(Event newEvent);

	private:
		// Event queue (list)
		std::list<Event>* m_eventQueue;
	};
}