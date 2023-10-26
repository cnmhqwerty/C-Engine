#include "stdafx.h"
#include <iostream>

#include "EventQueue.h"
#include "EventHandler.h"
#include "Event.h"

// placeholder file with a single function which says hello

namespace Runtime
{
	void RuntimeHello()
	{
		// Create event queue
		EventQueue* eventQueue = new EventQueue();

		// Create event
		Event* newEvent = new Event();
		newEvent->m_eventType = EventType::EVENT_KEY_DOWN;

		// Create a pointer of payload type to event payload
		KeyDownEventPayload* keyPayload = reinterpret_cast<KeyDownEventPayload*>(newEvent->m_payload);
		keyPayload->m_keyCode = 5;

		uint32_t array[3] = {1, 2, 3};
		eventQueue->CreateNewEvent(EventType::EVENT_MOUSE_DOWN, array);


		// Add event to event queue
		//eventQueue->AppendEvent(newEvent);

		eventQueue->ReadEvent();
		// Print event payload at index 0
		std::cout << "OUR EVENT TEAM IS BETTER THAN YOURS!!!!! = " << newEvent->m_payload[0] << std::endl;


	}
}