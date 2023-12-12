#include "SpriteRendererComponent.h"
#include "../Runtime/EngineRuntime.h"
#include "../Runtime/EditorRuntime.h"

void Graphics::SpriteRenderComponent::SetTexture()
{
	txt = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getSheet(TextureName.c_str(), true);
}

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
void Graphics::SpriteRenderComponent::SetPosOnScreen(float x, float y, float xScale, float yScale) {
	DestinationRect.x = x-w*xScale*0.5f;
	DestinationRect.y = y-h*yScale*0.5f;
	DestinationRect.w = w*xScale;
	DestinationRect.h = h*yScale;
}

void Graphics::SpriteRenderComponent::SetAngle(double Angle) {
	angle = Angle;
}

void Graphics::SpriteRenderComponent::PrepareTexture()
{
	Runtime::EngineRuntime::GetGraphics()->sheetmanager->addspritesheet(TextureName.c_str());
	txt = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getSheet(TextureName.c_str(), true);
}

void Graphics::SpriteRenderComponent::DrawSprite(bool isViewer) {
	//SDL_Point center = { DestinationRect.w / 2, DestinationRect.h / 2 }; // rotation center is the center of the sprite
	//SDL_RenderCopyEx(renderer, txt, NULL, &DestinationRect, angle,  &center, SDL_FLIP_NONE);

	// Set the graphics sprite depending on viewer
	if (isViewer) {
		Runtime::EditorRuntime::GetGraphics()->DrawSprite(TextureName.c_str(), DestinationRect.x, DestinationRect.y, w, h, angle);
	}
	else {
		Runtime::EngineRuntime::GetGraphics()->DrawSprite(TextureName.c_str(), DestinationRect.x, DestinationRect.y, w, h, angle);
	}
}

SDL_Rect Graphics::SpriteRenderComponent::GetDestinationRect()
{
	return DestinationRect;
}

void Graphics::SpriteRenderComponent::DrawAnimation() {

	SDL_RenderCopy(renderer, txt, &SourceRect, SpritePosAndSize);
}

void Graphics::SpriteRenderComponent::CycleAnimation()
{
	framecounter++;
	Runtime::EngineRuntime::GetGraphics()->sheetmanager->addanimsheet(TextureName.c_str());
	txt = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getAnimSheet(TextureName.c_str(), true);

	if (framecounter >= framespeed)
	{ 
		currentframe = (currentframe + 1) % animationFrames.size();
		framecounter = 0;
	}
}

bool Graphics::SpriteRenderComponent::operator<(SpriteRenderComponent* rhs)
{
	float rhsZ = rhs->owner->GetComponent<Runtime::TransformComponent>()->m_zPos;
	float lhsZ = owner->GetComponent<Runtime::TransformComponent>()->m_zPos;
	return(rhsZ < lhsZ);
}