#pragma once
#include <cstdint>

// Headers of event type files
#include "MouseEventPayload.h"
#include "KeyEventPayload.h"
#include "PhysicsEventPayload.h"
#include "CollisionEventPayload.h"
#include <combaseapi.h>

// Enum class to manage the different event types

namespace Runtime {
	enum struct EventType : uint32_t {
		NONE = 0,
		EVENT_MOUSE_DOWN,
		EVENT_MOUSE_UP,
		EVENT_MOUSE_SCROLL,
		EVENT_KEY_DOWN,
		EVENT_KEY_UP,
		EVENT_PHYSICS,
		EVENT_COLLISION,
	};
}