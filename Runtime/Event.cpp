#include "stdafx.h"
#include "Event.h"

Runtime::Event::Event() : m_eventType(Runtime::EventType::NONE), m_payload{0,0,0,0,0,0,0,0}
{
}

Runtime::Event::Event(EventType eventType, CollisionEventPayload newPayload)
{
}

Runtime::Event::Event(EventType _eventType) : m_eventType(_eventType), m_payload{ 0,0,0,0,0,0,0,0 }
{
}
