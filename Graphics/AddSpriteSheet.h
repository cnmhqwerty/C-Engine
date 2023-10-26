#pragma once
#include "stdafx.h"
#include <fstream>
#include <string>
#include <vector>

class SheetManager
{
private:
	std::vector<std::string> filenames;
public:
	SheetManager();
	~SheetManager();
	void addspritesheet(std::string Sheetname);
};