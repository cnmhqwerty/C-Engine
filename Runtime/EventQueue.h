#pragma once
#include "Event.h"

namespace Runtime
{
	class EventQueue
	{
	private:
		int head;
		int tail;
		static const int MAX_QUEUE = 16;
		Event queue[MAX_QUEUE];

	public:
		EventQueue();
		virtual ~EventQueue();

		void init() 
		{
			head = 0;
			tail = 0;
		}
		
		void AppendEvent(Event Event);
		void RemoveEvent();
		void ReadEvent();

		// Creating event functions
		void CreateMouseDownEvent(uint32_t mouseButton, uint32_t mouseX, uint32_t mouseY);
		void CreateMouseUpEvent(uint32_t mouseButton, uint32_t mouseX, uint32_t mouseY);
		void CreateMouseScrollEvent(uint32_t mouseWheelY);
		void CreateKeyDownEvent(uint32_t keyCode);
		void CreateKeyUpEvent(uint32_t keyCode);
		void CreatePhysicsEvent(uint32_t object1, uint32_t object2);
		void CreateCollisionEvent(uint32_t object1, uint32_t object2, bool enterState);
	};
}