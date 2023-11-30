#include "stdafx.h"
#include "EventHandler.h"

Runtime::EventHandler::EventHandler() : m_eventQueue(new std::list<Event>())
{
}

void Runtime::EventHandler::AddEvent(Event newEvent)
{
	// Create a new event and add it to the queue
}
