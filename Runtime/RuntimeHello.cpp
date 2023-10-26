#include "stdafx.h"
#include <iostream>

#include "EventQueue.h"
#include "EventHandler.h"
#include "Event.h"

// placeholder file with a single function which says hello

namespace Runtime
{
	void RuntimeHello()
	{
		// Create event queue
		EventQueue* eventQueue = new EventQueue();

		eventQueue->CreateMouseUpEvent(14, 53, 3287190);

		eventQueue->ReadEvent();

	}
}