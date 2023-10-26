#pragma once
#include "Event.h"
#include "Observer.h"
#include <vector>

namespace Runtime {
	class Subject
	{
	private:
		static const int MAX_OBSERVERS = 16;
		std::vector<Observer*> observers;
		int numObservers = 0;

	public:
		void addObserver(Observer* observer)
		{
			// Add to vector
			observers.push_back(observer);
			numObservers++;
		}

		void removeObserver(Observer* _observer)
		{
			// Remove observer from vector
			std::vector<Observer*>::iterator observerIt;
			for (observerIt = observers.begin(); observerIt != observers.end(); observerIt++) {
				if ((*observerIt) == _observer) {
					observers.erase(observerIt);
				}
			}
		}

	protected:
		void notify(Event event)
		{
			for (int i = 0; i < numObservers; i++)
			{
				observers[i]->onNotify(event);
			}
		}
	};
}