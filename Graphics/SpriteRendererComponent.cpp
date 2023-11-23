#include "SpriteRendererComponent.h"

void Graphics::SpriteRenderComponent::Start() 
{
}

void Graphics::SpriteRenderComponent::Update()
{

}

/*
void Graphics::SpriteRenderComponent::SetPosOnImage(int x, int y, int width, int height) {
	StartRect.x = x;
	StartRect.y = y;
	StartRect.w = width;
	StartRect.h = height;
}
*/
void Graphics::SpriteRenderComponent::SetPosOnScreen(int x, int y, int width, int height) {
	DestinationRect.x = x;
	DestinationRect.y = y;
	DestinationRect.w = width;
	DestinationRect.h = height;
}

void Graphics::SpriteRenderComponent::SetAngle(double Angle) {
	angle = Angle;
}

void Graphics::SpriteRenderComponent::DrawSprite() {
	
	SDL_Point center = { DestinationRect.w / 2, DestinationRect.h / 2 }; // rotation center is the center of the sprite
	SDL_RenderCopyEx(renderer, txt, NULL, &DestinationRect, angle,  &center, SDL_FLIP_NONE);
}


