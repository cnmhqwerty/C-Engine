#include "SheetManager.h"

SheetManager::SheetManager()
{
}

SheetManager::~SheetManager()
{
}

int SheetManager::addspritesheet(std::string Sheetname)
{
	for (int i = 0; i < spriteFiles.size(); i++) {
		if (spriteFiles[i] == Sheetname) {
			return 0;
		}
	}
	spriteFiles.push_back(Sheetname);
	return 1;
}

int SheetManager::addtexturesheet(std::string Sheetname)
{
	for (int i = 0; i < textureFiles.size(); i++) {
		if (textureFiles[i] == Sheetname) {
			return 0;
		}
	}
	textureFiles.push_back(Sheetname);
	return 1;
}

std::string SheetManager::getSheet(std::string Sheetname, bool isSpriteSheet)
{
	if (isSpriteSheet) {
		for (int i = 0; i < spriteFiles.size(); i++) {
			if (spriteFiles[i] == Sheetname) {
				return spriteFiles[i];
			}
		}
	}
	else {
		for (int i = 0; i < textureFiles.size(); i++) {
			if (textureFiles[i] == Sheetname) {
				return textureFiles[i];
			}
		}
	}
	return "Sheet not found";
}
