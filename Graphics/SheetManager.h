#pragma once
#include "stdafx.h"
#include <fstream>
#include <string>
#include <vector>

class SheetManager
{
private:
	std::vector<std::string> spriteFiles, textureFiles;
public:
	SheetManager();
	~SheetManager();
	int addspritesheet(std::string Sheetname);
	int addtexturesheet(std::string Sheetname);
	std::string getSheet(std::string Sheetname, bool isSpriteSheet);
};