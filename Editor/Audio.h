#pragma once
#include "EditVariables.h"
#include <iostream>

using namespace std;

namespace Editor
{
	class AudioValues;
	class EditVariables;
	class Audio
	{
	public:
		Audio(AudioValues& values, EditVariables& inputBox);
		virtual ~Audio();

		const static int MAX_SIZE = 20;

		char input[MAX_SIZE];
	};
}