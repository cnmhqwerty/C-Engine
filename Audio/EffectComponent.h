#pragma once
#include "../Runtime/component.h"
#include "Audio.h"
#include "SoundManager.h"

class Audio
{
	class EffectComponent : public Runtime::Component
	{
		SoundManager* sound;
		string fileName;
		bool loop;
	public:
		EffectComponent(SoundManager* sound, const string& fileName, bool loop) :
			Component(), sound(sound), fileName(fileName), loop(loop)
		{
		}

		virtual void Start() override
		{

		}

		virtual void Update() override
		{

		}
	};
};