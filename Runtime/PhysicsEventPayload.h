#pragma once
#include <cstdint>

/// <summary> Physics events </summary>

namespace Runtime {
	struct PhysicsEventPayload {
		uint32_t m_object1;
		uint32_t m_object2;
		uint32_t m_padding[6];
	};
}