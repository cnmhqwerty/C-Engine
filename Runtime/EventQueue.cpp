#include "stdafx.h"
#include <iostream>
#include "EventQueue.h"


namespace Runtime
{
	// Constructor / Destructor
	EventQueue::EventQueue()
	{
		this->init();
	}
	EventQueue::~EventQueue()
	{
	}


	// Functions
	void EventQueue::CreateNewEvent(EventType _eventType, uint32_t payload[])
	{
		Event* newEvent = new Event(_eventType);

		switch (_eventType)
		{
		case Runtime::EventType::NONE: {
			std::cout << "ERROR - EVENT TYPE IS 'EVENT_NONE'" << std::endl;
			break;
		}
		case Runtime::EventType::EVENT_MOUSE_DOWN: {
			std::cout << "EVENT_MOUSE_DOWN IN CREATE NEW EVENT" << std::endl;
			MouseButtonDownPayload* downPayload = reinterpret_cast<MouseButtonDownPayload*>(newEvent->m_payload);
			downPayload->m_mouseButton = payload[0];
			downPayload->m_mouseX = payload[1];
			downPayload->m_mouseY = payload[2];
			break;
		}
		case Runtime::EventType::EVENT_MOUSE_UP: {
			std::cout << "EVENT_MOUSE_UP IN CREATE NEW EVENT" << std::endl;
			MouseButtonUpPayload* upPayload = reinterpret_cast<MouseButtonUpPayload*>(newEvent->m_payload);
			upPayload->m_mouseButton = payload[0];
			upPayload->m_mouseX = payload[1];
			upPayload->m_mouseY = payload[2];
			break;
		}
		case Runtime::EventType::EVENT_MOUSE_SCROLL: {
			std::cout << "EVENT_MOUSE_SCROLL IN CREATE NEW EVENT" << std::endl;
			MouseScrollEventPayload* scrollPayload = reinterpret_cast<MouseScrollEventPayload*>(newEvent->m_payload);
			scrollPayload->m_wheelY = payload[0];
			break;
		}
		case Runtime::EventType::EVENT_KEY_DOWN: {
			std::cout << "EVENT_KEY_DOWN IN CREATE NEW EVENT" << std::endl;
			KeyDownEventPayload* keyPayload = reinterpret_cast<KeyDownEventPayload*>(newEvent->m_payload);
			keyPayload->m_keyCode = payload[0];
			break;
		}
		case Runtime::EventType::EVENT_KEY_UP: {
			std::cout << "EVENT_KEY_UP IN CREATE NEW EVENT" << std::endl;
			KeyUpEventPayload* keyPayload = reinterpret_cast<KeyUpEventPayload*>(newEvent->m_payload);
			keyPayload->m_keyCode = payload[0];
			break;
		}
		case Runtime::EventType::EVENT_PHYSICS: {
			std::cout << "EVENT_PHYSICS IN CREATE NEW EVENT" << std::endl;
			PhysicsEventPayload* physicsPayload = reinterpret_cast<PhysicsEventPayload*>(newEvent->m_payload);
			physicsPayload->m_object1 = payload[0];
			physicsPayload->m_object2 = payload[1];
			break;
		}
		case Runtime::EventType::EVENT_COLLISION: {
			std::cout << "EVENT_COLLISION IN CREATE NEW EVENT" << std::endl;
			CollisionEventPayload* collisionPayload = reinterpret_cast<CollisionEventPayload*>(newEvent->m_payload);
			collisionPayload->m_object1 = payload[0];
			collisionPayload->m_object2 = payload[1];
			break;
		}
		}
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::AppendEvent(Event* Event)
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

	void EventQueue::RemoveEvent()
	{
		//Moving head along effectivly deletes because all data is overwritten when tails moves to it
		head++;
		//loops head when reached end of queue
		if (head >= MAX_QUEUE)
		{
			head = 0;
		}
	}

	void EventQueue::ReadEvent()
	{
		// Temporary code to print queue of events
		std::cout << "Event to be removed: " << queue[head]->m_payload[0] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[1] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[2] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[3] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[4] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[5] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[6] << std::endl;
		std::cout << "Event to be removed: " << queue[head]->m_payload[7] << std::endl;
		

		//Code for reading and sending data away here
		RemoveEvent();
	}

}