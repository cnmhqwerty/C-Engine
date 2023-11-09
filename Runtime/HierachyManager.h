#pragma once
#include "stdafx.h"
#include "GameObject.h"
#include <vector>

namespace Runtime
{
	class HierachyManager
	{
	public:
		std::vector < GameObject* > objects;

		void AddObject();
		void RemoveObject(string name);
		void Start();
		void Update();
	};





}

