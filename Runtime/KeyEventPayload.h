#pragma once
#include <cstdint>

/// <summary> Key events </summary>

namespace Runtime {
	struct KeyDownEventPayload {
		uint32_t m_keyCode;
		uint32_t m_padding[7];
	};

	struct KeyUpEventPayload {
		uint32_t m_keyCode;
		uint32_t m_padding[7];
	};
}