#include "stdafx.h"
#include "EditorRuntime.h"

Runtime::HierachyManager* Runtime::EditorRuntime::sm_hierarchy = new Runtime::HierachyManager();

Runtime::EventQueue* Runtime::EditorRuntime::sm_eventQueue = new Runtime::EventQueue();

Graphics::Graphics* Runtime::EditorRuntime::sm_graphics = new Graphics::Graphics(800, 600);

Physics::PhysicsManager* Runtime::EditorRuntime::sm_physics = new Physics::PhysicsManager();

Runtime::TagManager* Runtime::EditorRuntime::sm_tagManager = new Runtime::TagManager(20);
