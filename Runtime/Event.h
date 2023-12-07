#pragma once
#include <iostream>
#include <cstdint>
#include <string>
#include "EventType.h"

/// <summary> Events: </summary>
/// <remarks> Stores an event type and allocates some memory for the payload </remarks>

namespace Runtime {
	struct Event {
		EventType m_eventType;
		uint32_t m_payload[8];

		Event();
		Event(EventType eventType, CollisionEventPayload newPayload);
		Event(EventType _eventType);
		virtual ~Event() = default;
	};
}


//Event {Event::EventType::EVENT_COLLISION, m_body1, m_body2, 1};