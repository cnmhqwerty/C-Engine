#include "SheetManager.h"

SheetManager::SheetManager()
{
}

SheetManager::~SheetManager()
{
}

int SheetManager::addspritesheet(const char* FileName)
{
	if (spriteFiles.find(FileName) == spriteFiles.end())
	{
		SDL_Surface* surface = IMG_Load(FileName);
		if (surface == nullptr) {
			return 0;
		}
		spriteFiles[FileName] = surface;
	}
	return 1;
}

int SheetManager::addtexturesheet(const char* FileName)
{
	if (textureFiles.find(FileName) == textureFiles.end())
	{
		SDL_Surface* surface = IMG_Load(FileName);
		if (surface == nullptr) {
			return 0;
		}
		textureFiles[FileName] = surface;
	}
	return 1;
}

SDL_Surface* SheetManager::getSheet(const char* Sheetname, bool isSpriteSheet)
{
	if (isSpriteSheet) 
	{
		return spriteFiles.find(Sheetname)->second;
	}
	else 
	{
		return textureFiles.find(Sheetname)->second;
	}
}
