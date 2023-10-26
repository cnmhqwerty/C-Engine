#include "TagsManager.h"

void Runtime::TagsManger::AddTag(string* tag)
{
	tags.push_back(tag);
}

void Runtime::TagsManger::RemoveTag(int index)
{
	tags.erase(remove(tags.begin(), tags.end(), index), tags.end());
}
