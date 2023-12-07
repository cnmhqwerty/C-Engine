#pragma once

#include <string>
#include <list>
#include <array>

namespace Runtime {

	//the properties that each tag should have - an ID and a name
	class TagProperty {
		std::string m_name;
		uint32_t m_id;
	public:
		void SetTagName(std::string newName) { if (m_id != 0) { m_name = newName; } }
		std::string GetName() { return m_name; }
		uint32_t GetTag() { return m_id; }

		TagProperty(uint32_t _id, std::string _name) : m_id(_id), m_name(_name) {}
	};

	//containing a list of tags with a max of 20 tags in total
	class TagManager {
		std::list<TagProperty*> m_tags;
		uint32_t m_tagLength;
	public:
		uint32_t GetLength() { return m_tagLength; }

		TagManager(uint32_t length) : m_tagLength(length) {
			//for loop to give each tag its specific ID
			for (int i = 0; i < m_tagLength; i++) {
				m_tags.push_back(new TagProperty(i, ""));
			}
			auto it = m_tags.begin();
			(*it)->SetTagName("default");
		}

		//method to return all tags (id & name)
		std::list<TagProperty*> GetTags() { return m_tags; }

		TagProperty* FindTagByName(std::string name)
		{
			for (TagProperty* tag : m_tags)
			{
				if (tag->GetName() == name)
				{
					return tag;
				}
			}
		}

		TagProperty* FindTagByID(uint32_t ID)
		{
			for (TagProperty* tag : m_tags)
			{
				if (tag->GetTag() == ID)
				{
					return tag;
				}
			}
		}

		//method to add a name to a tag ID
		void SetTagName(uint32_t index, std::string newName) {
			auto it = m_tags.begin();
			std::advance(it, index);
			(*it)->SetTagName(newName);
		}
	};
}
