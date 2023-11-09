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
	public:
		std::vector < GameObject* > objects;

		void AddObject();
		void AddObject(string name);
		GameObject* FindObject(string name);
		void RemoveObject(string name);
		void Start();
		void Update();

		std::set<string> usedNames;
	};





}

