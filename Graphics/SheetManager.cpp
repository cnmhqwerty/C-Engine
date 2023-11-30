#include "SheetManager.h"
#include <iostream>

SheetManager::SheetManager(SDL_Renderer* renderer) : Renderer(renderer)
{

}

SheetManager::~SheetManager()
{
}

int SheetManager::addspritesheet(const char* FileName)//use this to add a sprite image
{
	if (spriteFiles.find(FileName) == spriteFiles.end())
	{
		SDL_Surface* surface = IMG_Load(FileName);
		if (surface == nullptr) {
			return 0;
		}
		spriteFiles[FileName] = SDL_CreateTextureFromSurface(Renderer, surface);
		SDL_FreeSurface(surface);
	}
	return 1;
}

int SheetManager::addanimsheet(const char* FileName)//use this to add a sprite image
{
	if (spriteFiles.find(FileName) == spriteFiles.end())
	{
		SDL_Surface* surface = IMG_Load(FileName);
		if (surface == nullptr) {
			return 0;
		}
		spriteFiles[FileName] = SDL_CreateTextureFromSurface(Renderer, surface);
		SDL_FreeSurface(surface);
	}
	return 1;
}


int SheetManager::addtexturesheet(const char* FileName)//use this to add a texture image
{
	if (textureFiles.find(FileName) == textureFiles.end())
	{
		SDL_Surface* surface = IMG_Load(FileName);
		if (surface == nullptr) {
			return 0;
		}
		textureFiles[FileName] = SDL_CreateTextureFromSurface(Renderer, surface);
		SDL_FreeSurface(surface);
	}
	return 1;
}

SDL_Texture* SheetManager::getSheet(const char* Sheetname, bool isSpriteSheet)//looks for a defined sheetname
{
	if (isSpriteSheet) 
	{
		if (spriteFiles.find(Sheetname) == spriteFiles.end())
			return nullptr;
		else
			return spriteFiles.find(Sheetname)->second;
	}
	else 
	{
		return textureFiles.find(Sheetname)->second;
	}
}

SDL_Texture* SheetManager::getAnimSheet(const char* animSheetname, bool isAnimSheet)//looks for a defined sheetname
{
	if (isAnimSheet)
	{
		if (spriteFiles.find(animSheetname) == spriteFiles.end())
			return nullptr;
		else
			return spriteFiles.find(animSheetname)->second;
	}
	else
	{
		return textureFiles.find(animSheetname)->second;
	}
}
