#pragma once
#include <cstdint>
#include <string>
#include "EventType.h"

/// <summary> Events: </summary>
/// <remarks> Stores an event type and allocates some memory for the payload </remarks>

namespace Runtime {
	struct Event {
	public:
		EventType m_eventType;
		uint32_t m_payload[8];

	protected:
		Event();
		virtual ~Event() = default;
	};
}