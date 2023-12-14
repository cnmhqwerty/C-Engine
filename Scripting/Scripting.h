#pragma once
#include <fstream>
#include <sstream>
#include "../Runtime/Component.h"
#include "../Runtime/HierachyManager.h"
#include "../Input/Input.h"
#include <map>
// main header file for the rutime library which exposes the API for the runtime system
namespace Scripting
{
	void ScriptingHello(); // placeholder
	class ScriptComponent : public Runtime::Component
	{
	public:

		std::string filePath = "";
		ScriptComponent(const std::string& fileName) : Component(), scriptText(scriptText), m_filePath(fileName)
		{
			UpdateScriptFileName(fileName);
		}

		ScriptComponent() : Component(), scriptText(scriptText), m_filePath("")
		{

		}

		void UpdateScriptFileName(const std::string& fileName)
		{
			filePath = fileName;
			std::ifstream in_file(fileName);
			if (in_file.is_open())
			{
				// load the whole file into a string
				std::stringstream buffer;
				buffer << in_file.rdbuf();
				scriptText = buffer.str();
			}
			else
			{
				scriptText = "{}"; // empty table
			}
		}

		// Getters
		std::string GetFilePath() { return m_filePath; }
		void SetFilePath(std::string text) { m_filePath = text; }

		void SetVariableInScript(const std::string& varName, const std::string& value);
		void SetVariableInScript(const std::string& varName, double value);
		void SetVariableInScript(const std::string& varName, bool value);
		
		std::map<std::string, std::string> GetVariables();

		virtual void Start() override;
		virtual void Update() override;

		Runtime::Component* DuplicateComponent(uint32_t id) override
		{
			ScriptComponent* newComp = new ScriptComponent();
			return nullptr;
		}

	private:
		std::string m_filePath;
		std::string scriptText;
		std::string objectName;
	};

	void InitScripting();

}

