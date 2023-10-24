#pragma once
#include <cstdint>

// Enum class to manage the different event types

namespace Runtime {
	enum struct EventType : uint32_t {
		NONE = 0,
		EVENT_MOUSE,
		EVENT_KEY,
		EVENT_PHYSICS,
		EVENT_COLLISION,
	};
}