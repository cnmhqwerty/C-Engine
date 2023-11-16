#include "stdafx.h"
#include <iostream>

extern "C"
{
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
};

using namespace std;

// global lua state
lua_State* luaState;

void InitLua()
{
	luaState = luaL_newstate();
	luaL_openlibs(luaState);
}

void CloseLua()
{
	lua_close(luaState);
}

int ExecuteLuaCode(const std::string& code)
{
	return luaL_loadstring(luaState, code.c_str()) || lua_pcall(luaState, 0, 0, 0);
}

double GetGlobalNumberValue(const std::string& varName)
{
	lua_getglobal(luaState, varName.c_str());
	if (lua_isnumber(luaState, -1))
	{
		return lua_tonumber(luaState, -1);
	}
	return 0.0;
}

double GetNumberValueFromTable(const std::string& tableName, const std::string& element)
{
	lua_getglobal(luaState, tableName.c_str());
	if (lua_istable(luaState, -1))
	{
		lua_pushstring(luaState, element.c_str());
		lua_gettable(luaState, -2); // get tableName[element]
		if (lua_isnumber(luaState, -1))
			return lua_tonumber(luaState, -1);
	}
	return 0.0;
}

string GetStringValueFromTable(const std::string& tableName, const std::string& element)
{
	lua_getglobal(luaState, tableName.c_str());
	if (lua_istable(luaState, -1))
	{
		lua_pushstring(luaState, element.c_str());
		lua_gettable(luaState, -2); // get tableName[element]
		if (lua_isstring(luaState, -1))
			return lua_tostring(luaState, -1);
	}
	return string();
}

// example function that can be called from Lua. This one takes a single argument (string) 
// and returns a number (the length of the string)
extern "C" {
	static int stringLength(lua_State* L) {
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments");
			lua_error(L);
		}
		string argument = lua_tostring(L, 1);
		int result = argument.length();
		lua_pushnumber(L, result);        // push the result to the Lua stack
		return 1;						// return the number of results 
	}
}

// add a C function to the Lua VM, and bind it to a global name.
void BindFunction(lua_CFunction func, const string& luaName)
{
	lua_pushcfunction(luaState, func);
	lua_setglobal(luaState, luaName.c_str());
}

// a sample script. you would load this from a file, rather than have in in the code.
// it is stored as a single string with newlines. The approach I have taken here (not the only
// possible approach) is to make a script a lua table, and for functions in the script 
// to use the 'self' convention for accessing local variables. You can see how to use this when
// the function is called later on.

string sampleScript =
"{                                   \n"
"   --data                           \n"
"	time = 0,                        \n"
"                                    \n"
"	--callback functions             \n"
"	update = function(self, dt)      \n"
"		self.time = self.time + dt   \n"
"	end                              \n"
"}                                   \n";



namespace Scripting
{
	void ScriptingHello()
	{
		// a quick demo of using embedded Lua

		InitLua();   // start the VM    
		int ret = 0; // return value, 0 means success, non-zero is a failure.
		// run some lua code
		ret = ExecuteLuaCode("print(\"hello, world\")"); // run a single line of Lua

		BindFunction(stringLength, "myStrLen"); // bind a C++ function, then execute a single line of Lua that calls it
		ret = ExecuteLuaCode("print(myStrLen(\"bob\"))");

		// two instances of the same script with different global variable names
		ret = ExecuteLuaCode("object1 = " + sampleScript);
		ret = ExecuteLuaCode("object2 = " + sampleScript);

		// update object1 twice and object2 once - example of calling an 'event' function in the script
		ret = ExecuteLuaCode("object1:update(0.016)"); // note the ':' notation. This expands to "object1.update(object1, 0.016)"
		ret = ExecuteLuaCode("object1:update(0.016)");
		ret = ExecuteLuaCode("object2:update(0.016)");

		// getting values back from the VM. In this case, reading the 'time' variable from the two objects.
		cout << "object1.time is " << GetNumberValueFromTable("object1", "time") << endl;
		cout << "object2.time is " << GetNumberValueFromTable("object2", "time") << endl;

		CloseLua();


	}
}