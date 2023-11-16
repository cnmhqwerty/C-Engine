#pragma once
#include "Component.h"

namespace Runtime {
	class SpriteRendererComponent : Component {
	public:
		SpriteRendererComponent() : Component() {}
		virtual ~SpriteRendererComponent();
		void Start() override;
		void Update() override;
	};
}