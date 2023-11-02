#pragma once
#include "stdafx.h"
#include <fstream>
#include <string>
#include <map>
#include "SDL2_Image/include/SDL_image.h"

class SheetManager
{
private:
	std::map<std::string, SDL_Surface*> spriteFiles, textureFiles;
public:
	SheetManager();
	~SheetManager();
	int addspritesheet(const char* FileName);
	int addtexturesheet(const char* FileName);
	SDL_Surface* getSheet(const char* Sheetname, bool isSpriteSheet);
};