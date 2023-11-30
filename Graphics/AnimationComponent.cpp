#include "AnimationComponent.h"

void Graphics::AnimationComponent::Start()
{
}

void Graphics::AnimationComponent::Update()
{
	SpriteRenderComponent* sprite = dynamic_cast<SpriteRenderComponent*>(owner->GetComponent<SpriteRenderComponent>());

	const char* currentAnimation;
	static size_t currentIndex = 0;

	if (!animPaths.empty())
	{
		SDL_Delay(70);
		currentAnimation = animPaths[currentIndex].c_str();
		currentIndex = (currentIndex + 1) % animPaths.size();
	}
	std::vector<std::string> animPaths = {
		//getting filepaths
	};
}