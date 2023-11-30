#pragma once
#include "EditUIVars.h"
#include <iostream>

using namespace std;

namespace Editor 
{

	class UIValues;
	class EditVariables;

	class EditorUI
	{
	public:
			EditorUI(UIValues& uiValues, EditVariables& editVars);
			virtual ~EditorUI();
	};

}