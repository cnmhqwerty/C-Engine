#include "stdafx.h"
#include "EngineRuntime.h"

Runtime::HierachyManager* Runtime::EngineRuntime::sm_hierarchy = new Runtime::HierachyManager();

Runtime::EventQueue* Runtime::EngineRuntime::sm_eventQueue = new Runtime::EventQueue();

Graphics::Graphics* Runtime::EngineRuntime::sm_graphics = new Graphics::Graphics(800, 600);

Physics::PhysicsManager* Runtime::EngineRuntime::sm_physics = new Physics::PhysicsManager();

