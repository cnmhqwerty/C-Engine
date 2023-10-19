#pragma once
#include "Event.h"

class EventQueue {
public:
    EventNode* head;

    EventNode() 
    {
        this->head = nullptr;
    }

    void AddEvent(int data) {
        EventNode* newEvent = new EventNode(data);
        newEvent->next = this->head;
        this->head = newEvent;
    }
};