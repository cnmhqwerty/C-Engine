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
		std::vector < GameObject* > GetObjects()
		{
			return objects;
		}

		void AddObject();
		void AddObject(string name);
		GameObject* FindObject(string name);
		void RemoveObject(string name);
		void Start();
		void Update(float deltaTime);
		void DrawSprites();
		std::set<string> usedNames;
	};
}

