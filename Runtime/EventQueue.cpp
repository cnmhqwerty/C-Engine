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
		std::cout << "=================================================================================================" << std::endl;
		std::cout << "Event being removed: " << std::endl;
		// Temporary code to print queue of events
		for (int i = 0; i < sizeof(queue[head]->m_payload); i++) {
			if (queue[head]->m_payload[i] == 0) { break; }
			std::cout << "Value at index " << i << " has been being removed: " << queue[head]->m_payload[i] << std::endl;
		}
		std::cout << "=================================================================================================" << std::endl;

		//Code for reading and sending data away here
		RemoveEvent();
	}

#pragma region Creating Event Functions
	void EventQueue::CreateMouseDownEvent(uint32_t mouseButton, uint32_t mouseX, uint32_t mouseY)
	{
		Event* newEvent = new Event(EventType::EVENT_MOUSE_DOWN);
		MouseButtonDownPayload* downPayload = reinterpret_cast<MouseButtonDownPayload*>(newEvent->m_payload);
		downPayload->m_mouseButton = mouseButton;
		downPayload->m_mouseX = mouseX;
		downPayload->m_mouseY = mouseY;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreateMouseUpEvent(uint32_t mouseButton, uint32_t mouseX, uint32_t mouseY)
	{
		Event* newEvent = new Event(EventType::EVENT_MOUSE_UP);
		MouseButtonUpPayload* upPayload = reinterpret_cast<MouseButtonUpPayload*>(newEvent->m_payload);
		upPayload->m_mouseButton = mouseButton;
		upPayload->m_mouseX = mouseX;
		upPayload->m_mouseY = mouseY;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreateMouseScrollEvent(uint32_t mouseWheelY)
	{
		Event* newEvent = new Event(EventType::EVENT_MOUSE_SCROLL);
		MouseScrollEventPayload* scrollPayload = reinterpret_cast<MouseScrollEventPayload*>(newEvent->m_payload);
		scrollPayload->m_wheelY = mouseWheelY;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreateKeyDownEvent(uint32_t keyCode)
	{
		Event* newEvent = new Event(EventType::EVENT_KEY_DOWN);
		KeyDownEventPayload* keyPayload = reinterpret_cast<KeyDownEventPayload*>(newEvent->m_payload);
		keyPayload->m_keyCode = keyCode;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreateKeyUpEvent(uint32_t keyCode)
	{
		Event* newEvent = new Event(EventType::EVENT_KEY_UP);
		KeyUpEventPayload* keyPayload = reinterpret_cast<KeyUpEventPayload*>(newEvent->m_payload);
		keyPayload->m_keyCode = keyCode;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreatePhysicsEvent(uint32_t object1, uint32_t object2)
	{
		Event* newEvent = new Event(EventType::EVENT_PHYSICS);
		PhysicsEventPayload* physicsPayload = reinterpret_cast<PhysicsEventPayload*>(newEvent->m_payload);
		physicsPayload->m_object1 = object1;
		physicsPayload->m_object2 = object2;
		// Add to queue
		AppendEvent(newEvent);
	}

	void EventQueue::CreateCollisionEvent(uint32_t object1, uint32_t object2)
	{
		Event* newEvent = new Event(EventType::EVENT_COLLISION);
		CollisionEventPayload* collisionPayload = reinterpret_cast<CollisionEventPayload*>(newEvent->m_payload);
		collisionPayload->m_object1 = object1;
		collisionPayload->m_object2 = object2;
		// Add to queue
		AppendEvent(newEvent);
	}
#pragma endregion
}