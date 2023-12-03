#include "GameWindow.h"

Runtime::GameLoop* Editor::GameWindow::sm_activeLoop = nullptr;
bool Editor::GameWindow::sm_windowOpen = false;


Editor::GameWindow::GameWindow()
{
}

Editor::GameWindow::~GameWindow()
{
	if (sm_activeLoop) { delete sm_activeLoop; }
}
