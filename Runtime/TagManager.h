#pragma once

#include <string>
#include <list>
#include <array>

namespace Runtime {

	//the properties that each tag should have - an ID and a name
	class TagProperty {
		~TagProperty() {}

		std::string m_name;
		uint32_t m_id;
	public:
		void SetTagName(std::string newName) { if (m_id != 0) { m_name = newName; } }
		std::string GetName() { return m_name; }
		uint32_t GetTagID() { return m_id; }

		TagProperty(uint32_t _id, std::string _name) : m_id(_id), m_name(_name) {}
	};

	//containing a list of tags with a max of 20 tags in total
	class TagManager {
		std::list<TagProperty*>* m_tags;
		uint32_t m_tagLength;
	public:
		TagManager(uint32_t length) : m_tagLength(length), m_tags(new std::list<TagProperty*>()) {
			//for loop to give each tag its specific ID
			for (int i = 0; i < m_tagLength; i++) {
				if (i == 0) {
					m_tags->push_back(new TagProperty(i, "Default"));
					continue;
				}
				m_tags->push_back(new TagProperty(i, "NULL"));
			}
		}
		TagManager() : m_tagLength(0), m_tags(new std::list<TagProperty*>()) {

		}
		~TagManager() {
			delete m_tags;
		}

		//method to return all tags (id & name)
		uint32_t GetLength() { return m_tagLength; }
		std::list<TagProperty*>* GetTags() { return m_tags; }
		void SetLength(uint32_t newLength) {
			m_tagLength = newLength;
			// Populate list
			delete m_tags;
			m_tags = new std::list<TagProperty*>();
			for (int i = 0; i < m_tagLength; i++) {
				if (i == 0) {
					m_tags->push_back(new TagProperty(i, "Default"));
					continue;
				}
				m_tags->push_back(new TagProperty(i, "NULL"));
			}
		}

		TagProperty* FindTagByName(std::string name)
		{
			for (TagProperty* tag : (*m_tags))
			{
				if (tag->GetName() == name)
				{
					return tag;
				}
			}
		}

		TagProperty* FindTagByID(uint32_t ID)
		{
			for (TagProperty* tag : (*m_tags))
			{
				if (tag->GetTagID() == ID)
				{
					return tag;
				}
			}
		}

		//method to add a name to a tag ID
		void SetTagName(uint32_t index, std::string newName) {
			auto it = m_tags->begin();
			std::advance(it, index);
			(*it)->SetTagName(newName);
		}
	};
}
