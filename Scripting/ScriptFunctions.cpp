#include "stdafx.h"
#include "EngineRuntime.h"
#include "../Runtime/HierachyManager.h"
#include "scripting.h"
#include "Keyboard.h"
#include "Joystick.h"
extern "C"
{
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

// this is where to put engine functions bound to lua
// functions should be added to BindAllFunctions at the bottom

	static int SetObjectPosition(lua_State* L)
	{
		// expects three paramters, object name, x, y
		int n = lua_gettop(L);
		if (n != 3 || !(lua_isstring(L, 1) && lua_isnumber(L, 2) && lua_isnumber(L, 3)))
		{
			lua_pushliteral(L, "incorrect arguments - setobjectposition");
			lua_error(L);
		}
		else
		{
			string objName = lua_tostring(L, 1);
			float x = lua_tonumber(L, 2);
			float y = lua_tonumber(L, 3);
			Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objName);
			if (obj != nullptr)
			{
				Runtime::TransformComponent* tr = obj->GetComponent<Runtime::TransformComponent>();
				tr->m_xPos = x;
				tr->m_yPos = y;
				// if there is a physics component, need to update that position too
				Physics::Box2dComponent* phys = obj->GetComponent<Physics::Box2dComponent>();
				if ( phys != nullptr )
					phys->SetPosition(x, y);

			}
		}
		// no return value
		return 0;
	}

	static int SetObjectRotation(lua_State* L)
	{
		// expects three paramters, object name, x,
		int n = lua_gettop(L);
		if (n != 2 || !(lua_isstring(L, 1) && lua_isnumber(L, 2)))
		{
			lua_pushliteral(L, "incorrect arguments - setobjectrotation");
			lua_error(L);
		}
		else
		{
			string objName = lua_tostring(L, 1);
			float angle = lua_tonumber(L, 2);
			Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objName);
			if (obj != nullptr)
			{
				// todo: needs setposition in object class
				Runtime::TransformComponent* tr = obj->GetComponent<Runtime::TransformComponent>();
				tr->m_rotation = angle;
			}
		}
		// no return value
		return 0;
	}

	static int GetObjectPosition(lua_State* L)
	{
		// expects one parameter, object name
		int n = lua_gettop(L);
		double x = 0;
		double y = 0;
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - getobjectposition");
			lua_error(L);
		}
		else
		{
			string objName = lua_tostring(L, 1);
			Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objName);

			if (obj != nullptr)
			{

				// todo: needs setposition in object class
				Runtime::TransformComponent* tr = obj->GetComponent<Runtime::TransformComponent>();
				x = tr->m_xPos;
				y = tr->m_yPos;
			}
		}
		// put the two return values on the stack
		lua_pushnumber(L, x);
		lua_pushnumber(L, y);
		return 2;
	}

	static int GetChild(lua_State* L)
	{
		// expects two parameters, object name and child index, returns name or empty string
		int n = lua_gettop(L);
		string childName = "";

		if (n != 2 || !lua_isstring(L, 1) || !lua_isnumber(L, 2))
		{
			lua_pushliteral(L, "incorrect arguments - getchild");
			lua_error(L);
		}
		else
		{
			string objName = lua_tostring(L, 1);
			int index = (int)lua_tonumber(L, 2);
			Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objName);

			if (obj != nullptr)
			{
				// todo: needs setposition in object class
				Runtime::GameObject* pChild = obj->GetChildByIndex(index);
				if (pChild != nullptr)
					childName = pChild->name;
			}
		}
		lua_pushstring(L, childName.c_str());
		return 1;
	}

	int GetKeyDown(lua_State* L)
	{
		// expects a single string argument (name of the key)
		// queries global engine state for input, and returns a boolean
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - getkeydown");
			lua_error(L);
		}
		string argument = lua_tostring(L, 1);
		bool result = Input::Keyboard::Button(argument);
		lua_pushboolean(L, result);        // push the result to the Lua stack
		return 1;						// return the number of results 
	}

	int GetKeyPressed(lua_State* L)
	{
		// expects a single string argument (name of the key)
		// queries global engine state for input, and returns a boolean
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - getkeypressed");
			lua_error(L);
		}
		string argument = lua_tostring(L, 1);
		bool result = Input::Keyboard::ButtonDown(argument);
		lua_pushboolean(L, result);        // push the result to the Lua stack
		return 1;						// return the number of results 
	}

	int SpawnObject(lua_State* L)
	{
		// expects a single string argument (name of the object to duplicate for spawning)
		// returns the name of the newly spawned object, empty string if failed
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - spawnobject");
			lua_error(L);
		}
		string newName = "";
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			Runtime::GameObject* newObj = Runtime::EngineRuntime::GetHierarchy()->DuplicateObject(obj);
			// call start on the object
			newObj->Start();
			newName = newObj->name;
		}
		lua_pushstring(L, newName.c_str());   // push the result to the Lua stack
		return 1;							// return the number of results 
	}

	int AddImpulse(lua_State* L)
	{
		// arguments - name (string), x (number), y (number)
		// finds a Box2dComponent in the named object, adds a force (x,y) to it (impulse mode)
		int n = lua_gettop(L);
		if (n != 3 || !lua_isstring(L, 1) || !lua_isnumber(L, 2) || !lua_isnumber(L,3))
		{
			lua_pushliteral(L, "incorrect arguments - addimpulse");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			// find a physics component
			Physics::Box2dComponent* physComp = obj->GetComponent<Physics::Box2dComponent>();
			if (physComp != nullptr)
			{
				float x, y;
				x = lua_tonumber(L, 2);
				y = lua_tonumber(L, 3);
				physComp->ApplyImpulse(x, y);
			}
		}
		return 0; // no results, this one's a procedure
	}

	int PlaySFX(lua_State* L)
	{
		// arguments - name (string)
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - playsfx");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			// find an effect component
			Audio::EffectComponent *eff = obj->GetComponent<Audio::EffectComponent>();
			if (eff != nullptr)
			{
				eff->PlaySfx();
			}
		}
		return 0; // no results, this one's a procedure
	}

	int PlayMusic(lua_State* L)
	{
		// arguments - name (string)
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - PlayMusic");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			// find an effect component
			Audio::MusicComponent* eff = obj->GetComponent<Audio::MusicComponent>();
			if (eff != nullptr)
			{
				eff->Play();
			}
		}
		return 0; // no results, this one's a procedure
	}

	int MuteMusic(lua_State* L)
	{
		Mix_Music* Music;

		// arguments - name (string)
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - MuteMusic");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			// find an effect component
			Audio::MusicComponent* eff = obj->GetComponent<Audio::MusicComponent>();
			Music = Mix_LoadMUS(eff->GetFileName().c_str());
			if (eff != nullptr)
			{
				eff->Volume(Music);
			}
		}
		return 0; // no results, this one's a procedure
	}

	int MuteSfx(lua_State* L)
	{
		Mix_Music* Music{};

		// arguments - name (string)
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - MuteSfx");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);
		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			// find an effect component
			Audio::EffectComponent* eff = obj->GetComponent<Audio::EffectComponent>();
			if (eff != nullptr)
			{
				eff->Volume(Music, 0);
			}
		}
		return 0; // no results, this one's a procedure
	}

	int GetControllerStickInput(lua_State* L)
	{
		// string argument ("left" or "right", returns (x,y) tuple in [-1,1])
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - GetCOntrollerStickInput");
			lua_error(L);
		}
		string axisName = lua_tostring(L, 1);

		int x, y;
		if (axisName == "left")
		{
			x = Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftStickHorizontal);
			y = Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftStickVertical);
		}
		else if (axisName == "right")
		{
			x = Input::Joystick::GetAxis(0, Input::Joystick::Axis::RightStickHorizontal);
			y = Input::Joystick::GetAxis(0, Input::Joystick::Axis::RightStickVertical);
		}
		else // triggers
		{
			x = Input::Joystick::GetAxis(0, Input::Joystick::Axis::LeftTrigger);
			y = Input::Joystick::GetAxis(0, Input::Joystick::Axis::RightTrigger);
		}

		int deadZone = 2000;
		if (abs(x) < deadZone) x = 0;
		if (abs(y) < deadZone) y = 0;
		if (x > 0)
			x -= deadZone;
		else if (x < 0)
			x += deadZone;

		if (y > 0)
			y -= deadZone;
		else if (y < 0)
			y += deadZone;

		float xMod, yMod;
		xMod = (float)x / (32768 - deadZone);
		yMod = (float)y / (32768 - deadZone);

		lua_pushnumber(L, xMod);
		lua_pushnumber(L, yMod);

		return 2; 
	}
	int GetControllerButton(lua_State* L)
	{
		// string argument ("A", "X", "B", "Y"), returns bool
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - GetControllerButton");
			lua_error(L);
		}
		string buttonName = lua_tostring(L, 1);

		bool result = false;
		if (buttonName == "A")
			result = Input::Joystick::GetButton(0, Input::Joystick::Button::A);
		else if (buttonName == "B")
			result = Input::Joystick::GetButton(0, Input::Joystick::Button::B);
		else if (buttonName == "Y")
			result = Input::Joystick::GetButton(0, Input::Joystick::Button::Y);
		else if (buttonName == "X")
			result = Input::Joystick::GetButton(0, Input::Joystick::Button::X);

		lua_pushboolean(L, result);
		return 1;
	}
	
	int DestroyObject(lua_State* L)
	{
		int n = lua_gettop(L);
		if (n != 1 || !lua_isstring(L, 1))
		{
			lua_pushliteral(L, "incorrect arguments - DestroyObject");
			lua_error(L);
		}
		string objectName = lua_tostring(L, 1);

		Runtime::GameObject* obj = Runtime::EngineRuntime::GetHierarchy()->FindObject(objectName);
		if (obj != nullptr)
		{
			Runtime::Flaggable* flaggable = obj->GetComponent<Runtime::Flaggable>();
			if (flaggable != nullptr)
			{
				flaggable->Destroy();
			}
		}
		return 0; //no results, this one's procedure
	}
} // extern "C"

// add a C function to the Lua VM, and bind it to a global name.
void BindFunction(lua_State* L,lua_CFunction func, const string& luaName)
{
	lua_pushcfunction(L, func);
	lua_setglobal(L, luaName.c_str());
}

void BindAllFunctions(lua_State* L)
{
	// bind the engine functions
	BindFunction(L, SetObjectPosition, "set_object_position"); // name (str), x (num), y(num) : void
	BindFunction(L, SetObjectRotation, "set_object_rotation"); // name (str), angle (num) : void
	BindFunction(L, GetObjectPosition, "get_object_position"); // name(str) : x(num), y(num)
	BindFunction(L, GetChild, "get_child"); // name(str), index (num) : child(string)	
	BindFunction(L, GetKeyDown, "get_key_down"); // key(str) : bool
	BindFunction(L, GetKeyPressed, "get_key_pressed"); // key(str) : bool
	BindFunction(L, SpawnObject, "spawn_object");  // name (str) : str (new object name, "" if failed)
	BindFunction(L, AddImpulse, "add_impulse"); // name (str), x(num), y(num) : void
	BindFunction(L, PlaySFX, "play_sound"); // name (str) : void
	BindFunction(L, GetControllerStickInput, "get_controller_axis"); // name (str, left, right or triggers) : number, number (x,y)
	BindFunction(L, GetControllerButton, "get_controller_button"); // name (str, A, B, X, Y) : bool
	BindFunction(L, DestroyObject, "destroy_object"); // name (str)
}