#pragma once
#include <cstdint>

/// <summary> Collision events </summary>

namespace Runtime {
	struct CollisionEventPayload {
		uint32_t m_object1;
		uint32_t m_object2;
		uint32_t m_enterState;
		uint32_t m_padding[5];
	};
}