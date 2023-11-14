#pragma once
#include <fstream>
#include <sstream>
#include "../Runtime/Component.h"
#include "../Runtime/HierachyManager.h"
#include "../Input/Input.h"
// main header file for the rutime library which exposes the API for the runtime system
namespace Scripting
{
	void ScriptingHello(); // placeholder

	class ScriptComponent : public Runtime::Component
	{
	public:
		ScriptComponent(const std::string& fileName, const std::string& objectName) : Component(), scriptText(scriptText), objectName(objectName) 
		{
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
		virtual void Start() override; 
		virtual void Update(float deltaTime) override; 

	private:
		std::string scriptText;
		std::string objectName;
	};

	void InitScripting(Runtime::HierachyManager *, Input::KeyboardInput *);

}

