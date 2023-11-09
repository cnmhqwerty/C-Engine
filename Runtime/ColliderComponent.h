#pragma once
#include "Component.h"

namespace Runtime {
	class ColliderComponent : Component {
		ColliderComponent() : Component() {}
		virtual ~ColliderComponent();

		void Start() override;
		void Update() override;
	};
}