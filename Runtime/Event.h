#pragma once
#include "stdafx.h"

namespace Runtime
{
	class EventNode
	{
	public:
		int data;
		EventNode* next;

		EventNode(int data) 
		{
			this->data = data;
			this->next = nullptr;
		}
	};


}