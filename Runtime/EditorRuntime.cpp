#include "stdafx.h"
#include "EditorRuntime.h"

Runtime::GameLoop* Runtime::EditorRuntime::sm_gameLoop = new Runtime::GameLoop(true);

Runtime::HierachyManager* Runtime::EditorRuntime::sm_hierarchy = new Runtime::HierachyManager();

Graphics::Graphics* Runtime::EditorRuntime::sm_graphics = new Graphics::Graphics(800, 600);

Runtime::TagManager* Runtime::EditorRuntime::sm_tagManager = new Runtime::TagManager(20);
