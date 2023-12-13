#include "SpriteRendererComponent.h"
#include "../Runtime/EngineRuntime.h"

void Graphics::SpriteRenderComponent::SetTextureName(std::string name)
{
	// Get texture by new name
	m_textureName = name;
	Runtime::EngineRuntime::GetGraphics()->sheetmanager->addspritesheet(m_textureName.c_str());
	// Texture
	m_texture = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getSheet(m_textureName.c_str(), true);
}

void Graphics::SpriteRenderComponent::SetTexture()
{
	m_texture = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getSheet(m_textureName.c_str(), true);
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
	Runtime::EngineRuntime::GetGraphics()->sheetmanager->addspritesheet(m_textureName.c_str());
	m_texture = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getSheet(m_textureName.c_str(), true);
}

void Graphics::SpriteRenderComponent::DrawSprite() {
	//SDL_Point center = { DestinationRect.w / 2, DestinationRect.h / 2 }; // rotation center is the center of the sprite
	//SDL_RenderCopyEx(renderer, m_texture, NULL, &DestinationRect, angle,  &center, SDL_FLIP_NONE);

	// Set the graphics sprite depending on viewer
	Runtime::EngineRuntime::GetGraphics()->DrawSprite(m_textureName.c_str(), DestinationRect.x, DestinationRect.y, w, h, angle);
}

SDL_Rect Graphics::SpriteRenderComponent::GetDestinationRect()
{
	return DestinationRect;
}

void Graphics::SpriteRenderComponent::DrawAnimation() {

	SDL_RenderCopy(renderer, m_texture, &SourceRect, SpritePosAndSize);
}

void Graphics::SpriteRenderComponent::CycleAnimation()
{
	framecounter++;
	Runtime::EngineRuntime::GetGraphics()->sheetmanager->addanimsheet(m_textureName.c_str());
	m_texture = Runtime::EngineRuntime::GetGraphics()->sheetmanager->getAnimSheet(m_textureName.c_str(), true);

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

Graphics::SpriteRenderComponent::SpriteRenderComponent(uint32_t ownerID) : Component(ownerID)
{
	w = 1.0f;
	h = 1.0f;
	renderer = Runtime::EngineRuntime::GetGraphics()->GetRenderer();
}
