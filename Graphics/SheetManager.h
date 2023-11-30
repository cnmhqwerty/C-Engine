#pragma once
#include "stdafx.h"
#include <fstream>
#include <string>
#include <map>
#include "SDL2_Image/include/SDL_image.h"

class SheetManager
{
private:
	std::map<std::string, SDL_Texture*> spriteFiles, textureFiles;
	SDL_Renderer* Renderer;
public:
	SheetManager(SDL_Renderer* renderer);
	~SheetManager();
	int addspritesheet(const char* FileName);
	int addanimsheet(const char* FileName);
	int addtexturesheet(const char* FileName);
	SDL_Texture* getSheet(const char* Sheetname, bool isSpriteSheet);
	SDL_Texture* getAnimSheet(const char* animSheetname, bool isAnimSheet);
};