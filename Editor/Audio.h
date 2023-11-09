#pragma once
#include "EditVariables.h"

namespace Editor
{
	class AudioValues;
	class EditVariables;
	class Audio
	{
	public:
		Audio(AudioValues& values, EditVariables& inputBox);
		virtual ~Audio();
	};
}