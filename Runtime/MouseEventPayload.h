#pragma once
#include <cstdint>

/// <summary> Mouse events </summary>

namespace Runtime {
	struct MouseButtonDownPayload {
		uint32_t m_mouseButton;
		uint32_t m_mouseX;
		uint32_t m_mouseY;
		uint32_t m_padding[5];
	};

	struct MouseButtonUpPayload {
		uint32_t m_mouseButton;
		uint32_t m_mouseX;
		uint32_t m_mouseY;
		uint32_t m_padding[5];
	};

	struct MouseScrollEventPayload {
		uint32_t m_wheelY;
		uint32_t m_padding[7];
	};
}