#pragma once
#include <vector>
#include <string>

using namespace std;

namespace Runtime
{
	class TagsManger
	{
	public:
		vector<string*> tags;

		void AddTag(string* tag);
		void RemoveTag(int index);
		void SetTag(string tag);
	};
}