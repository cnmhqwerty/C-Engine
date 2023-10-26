#include "AddSpriteSheet.h"

SheetManager::SheetManager()
{
}

SheetManager::~SheetManager()
{
}

void SheetManager::addspritesheet(std::string Sheetname)
{
	for (int i = 0; i < filenames.size(); i++) {
		if (filenames[i] == Sheetname) {
			return;
		}
	}
	filenames.push_back(Sheetname);
}
