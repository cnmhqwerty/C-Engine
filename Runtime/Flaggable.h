#include <stdint.h>
#pragma once
namespace Runtime {
	constexpr uint32_t enabled = (1 << 0);
	constexpr uint32_t visible = (1 << 1);
	constexpr uint32_t destroying = (1 << 2);

	class Flaggable
	{
	protected:
		uint32_t flags = 0;
	public:
		Flaggable()
		{
			flags = flags & (enabled | visible);//set to enabled and visible
		}
		//return flags
		bool isEnabled()
		{
			return true;
			return ((flags & enabled) == enabled);
		}
		bool isVisible()
		{
			return true;
			return ((flags & visible) == visible);
		}
		bool needsDestroying()
		{
			return ((flags & destroying) == destroying);
		}
		//set flags true
		void Enable()
		{
			flags = flags | enabled;
		}
		void SetVisible()
		{
			flags = flags | visible;
		}
		void Destroy()
		{
			flags = flags | destroying;
		}
		//set flags false
		void Disable()
		{
			flags = flags & ~enabled;
		}
		void SetInvisible()
		{
			flags = flags & ~visible;
		}
	};
}

