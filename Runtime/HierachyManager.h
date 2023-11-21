#pragma once
#include "stdafx.h"
#include "GameObject.h"
#include <vector>
#include <string>
#include <set>

namespace Runtime
{
	class HierachyManager
	{
		std::vector < GameObject* > objects;
	public:
		HierachyManager() : m_idCounter(0) {}

		const std::vector < GameObject* >& GetObjects()
		{
			return objects;
		}

		GameObject* AddObject();
		GameObject* AddObject(string name);
		GameObject* AddObject(string name, uint32_t id, string tag);
		GameObject* FindObject(string name);
		void RemoveObject(string name);
		void Start();
		void Update();

		std::set<string> usedNames;
		uint32_t m_idCounter;
	};
}

