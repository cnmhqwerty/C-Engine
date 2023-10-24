#pragma once
#include <cstdint>

/// <summary> Mouse events </summary>

namespace {
	struct MouseMovedEventPayload {
		uint32_t m_mouseX;
		uint32_t m_mouseY;
		uint32_t m_padding[6];
	};

	struct MouseButtonClickedPayload {
		uint32_t m_mouseButton;
		uint32_t m_padding[7];
	};

	struct MouseButtonReleasedPayload {
		uint32_t m_mouseButton;
		uint32_t m_padding[7];
	};

	struct MouseScrollEventPayload {
		uint32_t m_wheelY;
		uint32_t m_passing[7];
	};
}