#include "stdafx.h"
#include "EngineRuntime.h"

Runtime::HierachyManager* Runtime::EngineRuntime::sm_hierarchy = new Runtime::HierachyManager();

Runtime::EventQueue* Runtime::EngineRuntime::sm_eventQueue = new Runtime::EventQueue();

Graphics::Graphics* Runtime::EngineRuntime::sm_graphics = new Graphics::Graphics(1080, 1920);
