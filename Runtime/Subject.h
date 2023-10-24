#pragma once
#include "Event.h"
#include "Observer.h"
#include <vector>

class Subject
{
private:
	static const int MAX_OBSERVERS = 16;
	std::vector<Observer*> observers;
	int numObservers = 0;

public:
	void addObserver(Observer* observer)
	{
		// Add to array
		observers.push_back(observer);
		numObservers++;
	}

	void removeObserver(Observer* observer)
	{
		int i = 0;
		// Remove from array
		for (auto observ : observers) 
		{
			if (observ == observer) 
			{
				observers.erase(observers.at(i));
				observers.erase(observers.begin());
			}
			i++;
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