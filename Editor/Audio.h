#pragma once

namespace Editor
{
	class Audio
	{
	public:
		Audio();
		virtual ~Audio();

		bool isMuted;
		bool isLooped;
		bool playOnAwake;
		int  priority;
		int  pitch;
		int  reverb;
		float volume;
	};
}